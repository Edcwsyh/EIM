/*
    > File Name: DBConfMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月27日 星期六 14时58分25秒
*/

#include "DBConfMgr.hpp"
#include <cstdio>
#include <ios>
#include <string>
#include <string_view>
#include <fstream>
#include <unordered_map>
#include <utility>
#include "exception/EdcBaseException.hpp"
#include "log/LogMgr.hpp"
#include "DataBaseError.h"
#include "framework/ConfigMgr.hpp"

namespace DB{

DBConfMgr::DBConfMgr() {
    m_info[POS_HOST] = Edc::ConfigMgr::instance().get_value( "DB.host" );
    m_info[POS_DATABASE] = Edc::ConfigMgr::instance().get_value( "DB.database" );
    m_info[POS_PASSWORD] = Edc::ConfigMgr::instance().get_value( "DB.password" );
    m_info[POS_USERNAME] = Edc::ConfigMgr::instance().get_value( "DB.username" );
    m_port = Edc::ConfigMgr::instance().get_uvalue( "DB.port" );
}


std::string DBConfMgr::debug_info() const noexcept {
    char buffer[ BUFSIZ ];
    snprintf( buffer, BUFSIZ, "{ username : %s, password : %s, host : %s:%u, database : %s }", 
        get_username(), get_password(), get_host(), get_port(), get_database() 
    );
    return buffer;
}

}
