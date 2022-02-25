/*
    > File Name: DBDispenser.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月23日 星期三 18时04分10秒
*/

#include "DBDispenser.hpp"
#include "base/Singleton.hpp"
#include "framework/ConfigMgr.hpp"

namespace DB {

void DBDispener::init() {
    Edc::ConfigMgr& stConfigMgr = Edc::ConfigMgr::instance();
    const std::string& strIp = stConfigMgr.get_value("ip");
    int iPort = stConfigMgr.get_ivalue("port");
    m_oServer = std::move( Edc::Socket( strIp, iPort ) );
    m_oEPollMgr.register_event( EPOLLIN | EPOLLET, m_oServer );

    //TODO 执行器初始化
}

}
