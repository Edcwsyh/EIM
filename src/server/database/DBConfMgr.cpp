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

namespace database {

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
            //TODO 抛异常
        }
        auto keyEnd = keyStart;
        for ( ;keyEnd != buffer.end() && *keyEnd != ']'; ++keyEnd );
        if ( buffer.end() == keyEnd ) {
            //TODO 抛异常
        }
        auto valueStart = keyEnd;
        for ( ;valueStart != buffer.end() && *valueStart != ':'; ++valueStart );
        ++valueStart;
        if ( buffer.end() >= valueStart ) {
            //TODO 抛异常
        }
        mapReadData.emplace( std::string( keyStart, keyEnd ), std::string() );
    }
    for ( uint32_t index = 0; index < NUM_MEMBER; ++index ) {
        auto finder = mapReadData.find( s_key[index].data() );
        if ( mapReadData.end() == finder ) {
            //TODO 抛异常
        }
        m_info[index] = finder->second;
    }
    if ( auto finder = mapReadData.find( KEY_PORT.data() ); mapReadData.end() != finder ) {
        m_port = std::stoul( finder->second );
    } else {
        //TODO 抛异常
    }
}

}
