/*
    > File Name: ConfigMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月23日 星期四 17时25分09秒
*/

#include "ConfigMgr.hpp"
#include "base/Singleton.hpp"
#include "exception/EdcBaseException.hpp"
#include "FrameworkErrorCode.h"
#include "tools/String/StringTools.hpp"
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
        auto strs = Singleton<StringTools>::instance().split( buffer, ":" );
        if ( 2 != strs.size() ) {
            throw EdcTerminationException(  
                FrameError::ERROR_FORMAT_CONFIG_FILE, 
                "The configuration file format is incorrect, read info : %s", 
                buffer.c_str() );
        }
        std::string key = 
            Singleton<StringTools>::instance().midstr( strs[0], "\\[", "]" );
        std::string value = 
            Singleton<StringTools>::instance().midstr( strs[1], "\"", "\"" );
        if ( key.empty() || value.empty() ) {
            throw EdcTerminationException( 
                FrameError::ERROR_FORMAT_CONFIG_FILE, 
                "Read key or value fail, key : %s, value : %s", 
                strs[0].c_str(), strs[1].c_str()
            );
        }
        m_configMap[key] = value;
    }
    inFile.close();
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
