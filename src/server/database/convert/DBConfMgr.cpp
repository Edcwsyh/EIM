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
#include "framework/ConfigMgr.hpp"

namespace DB{

DBConfMgr::DBConfMgr() {
    m_info[POS_HOST] = Edc::ConfigMgr::instance().get_value( "DB.host" );
    m_info[POS_DATABASE] = Edc::ConfigMgr::instance().get_value( "DB.database" );
    m_info[POS_PASSWORD] = Edc::ConfigMgr::instance().get_value( "DB.password" );
    m_info[POS_USERNAME] = Edc::ConfigMgr::instance().get_value( "DB.username" );
    m_port = Edc::ConfigMgr::instance().get_uvalue( "DB.port" );
}

}
