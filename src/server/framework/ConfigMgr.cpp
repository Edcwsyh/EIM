/*
    > File Name: ConfigMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月23日 星期四 17时25分09秒
*/

#include "ConfigMgr.hpp"
#include "exception/EdcBaseException.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <cstring>
#include <string_view>
#include <utility>

namespace Edc {

ConfigMgr::ConfigMgr( const char* file ):m_configFile( file ) {
    build();
}

void ConfigMgr::build() {
    std::ifstream inFile( m_configFile );
    std::string buffer;
    while ( std::getline( inFile, buffer ) ) {
        //分割字符串
        auto strs = split( buffer, ':' );
        if ( 2 != strs.size() ) {
            throw EdcTerminationException( "Edc::ConfigMgr", 
                    "The configuration file format is incorrect, read info : %s", buffer.c_str() );
        }
        std::string key = get_quotes_value( strs[0] );
        std::string value = get_quotes_value( strs[1] );
        m_configMap[key] = value;
    }
}

std::string ConfigMgr::get_quotes_value( std::string& str ) const {
    auto keyStart = str.begin(); 
    for ( ;keyStart != str.end() && *keyStart != '\"'; ++keyStart ); //找到第一个引号
    if ( str.end() == keyStart ) {
        throw EdcTerminationException( "Edc::ConfigMgr", 
                "The configuration file format is incorrect, read info : %s", str.c_str() );
    }
    auto keyEnd = keyStart;
    for ( ;keyEnd != str.end() && *keyEnd != '\"'; ++keyEnd ); //找到第二个引号
    if ( str.end() == keyEnd ) {
        throw EdcTerminationException( "Edc::ConfigMgr", 
                "The configuration file format is incorrect, read info : %s", str.c_str() );
    }
    if ( keyEnd - 1 < keyStart + 1 ){
        throw EdcTerminationException( "Edc::ConfigMgr", 
                "There's nothing in quotes, read info : %s", str.c_str() );
    }
    return std::string( keyStart, keyEnd );
}

std::vector<std::string> ConfigMgr::split( std::string& str, char word ) const noexcept {
    // 默认启用RVO，无需move返回值
    std::vector<std::string> result;
    std::stringstream ss( str );
    std::string temp;
    while ( std::getline( ss, temp, word ) ) {
        result.push_back( std::move( temp ) );
    }
    return result;
}

const std::string& ConfigMgr::get_value( const char* key ) const {
    if ( auto finder = m_configMap.find( key ); m_configMap.end() == finder ) {
        throw EdcTerminationException( "Edc::ConfigMgr", "Key value not found : %s", key );
    } else {
        return finder->second;
    }
}

}
