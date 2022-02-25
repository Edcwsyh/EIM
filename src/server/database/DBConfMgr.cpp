/*
    > File Name: DBConfMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月27日 星期六 14时58分25秒
*/

#include "DBConfMgr.hpp"
#include <ios>
#include <string>
#include <string_view>
#include <fstream>
#include <unordered_map>
#include <utility>
#include "exception/EdcBaseException.hpp"
#include "log/LogMgr.hpp"
#include "DataBaseError.h"

namespace DB{

DBConfMgr::DBConfMgr( std::string_view config ): m_port( DEFAULT_PORT ) {
    m_info[POS_HOST] = DEFAULT_HOST;
    read( config );
}

void DBConfMgr::read( std::string_view config ) {
    std::ifstream inFile( config.data() );
    std::unordered_map<std::string, std::string> mapReadData;
    std::string buffer;

    //提取配置文件中的键值对
    while ( std::getline( inFile, buffer ) ) {
        auto keyStart = buffer.begin();
        for ( ;keyStart != buffer.end() && *keyStart != '['; ++keyStart );
        if ( buffer.end() == keyStart ) {
            throw EdcTerminationException( -1, "The configuration file format is incorrect" );
        }
        auto keyEnd = keyStart;
        for ( ;keyEnd != buffer.end() && *keyEnd != ']'; ++keyEnd );
        if ( buffer.end() == keyEnd ) {
            throw EdcTerminationException( -1, "The configuration file format is incorrect" );
        }
        auto valueStart = keyEnd;
        for ( ;valueStart != buffer.end() && *valueStart != ':'; ++valueStart );
        ++valueStart;
        if ( buffer.end() >= valueStart ) {
            throw EdcTerminationException( -1, "The configuration file format is incorrect" );
        }
        mapReadData.emplace( std::string( keyStart, keyEnd ), std::string() );
    }
    for ( uint32_t index = 0; index < NUM_MEMBER; ++index ) {
        auto finder = mapReadData.find( s_key[index].data() );
        if ( mapReadData.end() == finder ) {
            throw EdcTerminationException( -1, "The configuration file format is incorrect" );
        }
        m_info[index] = finder->second;
    }
    if ( auto finder = mapReadData.find( KEY_PORT.data() ); mapReadData.end() != finder ) {
        m_port = std::stoul( finder->second );
    } else {
        throw EdcTerminationException( -1, "The configuration file format is incorrect" );
    }
}

}
