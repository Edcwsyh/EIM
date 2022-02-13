/*
    > File Name: ConfigMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月23日 星期四 17时25分09秒
*/

#include "ConfigMgr.hpp"
#include "exception/EdcBaseException.hpp"
#include "FrameworkErrorCode.h"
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
    if ( !inFile.is_open() ) {
        throw EdcTerminationException( 
            FrameError::ERROR_OPEN_FILE, 
            "Failed to open file : %s", m_configFile.c_str() );
    }
    std::string buffer;
    while ( std::getline( inFile, buffer ) ) {
        //分割字符串
        auto strs = split( buffer, ':' );
        if ( 2 != strs.size() ) {
            throw EdcTerminationException(  
                FrameError::ERROR_FORMAT_CONFIG_FILE, 
                "The configuration file format is incorrect, read info : %s", 
                buffer.c_str() );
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
        throw EdcTerminationException(  
            FrameError::ERROR_FORMAT_CONFIG_FILE, 
            "The configuration file format is incorrect, read info : %s", str.c_str() );
    }
    auto keyEnd = keyStart + 1;
    for ( ;keyEnd != str.end() && *keyEnd != '\"'; ++keyEnd ); //找到第二个引号
    if ( str.end() == keyEnd ) {
        throw EdcTerminationException( 
            FrameError::ERROR_FORMAT_CONFIG_FILE, 
            "The configuration file format is incorrect, read info : %s", str.c_str() );
    }
    if ( keyEnd - 1 < keyStart + 1 ){
        throw EdcTerminationException( 
            FrameError::ERROR_FORMAT_CONFIG_FILE, 
            "There's nothing in quotes, read info : %s", str.c_str() );
    }
    return std::string( keyStart + 1, keyEnd );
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
        throw EdcTerminationException( 
                FrameError::ERROR_NOT_CONFIG_KEY, 
                "Key value not found : %s", key );
    } else {
        return finder->second;
    }
}

}
