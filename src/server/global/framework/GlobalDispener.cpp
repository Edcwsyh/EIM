/*
    > File Name: GlobalDispener.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月25日 星期二 17时15分48秒
*/

#include "GlobalDispener.hpp"
#include "BaseMsgMgr.hpp"
#include "GlobalMsgMgr.hpp"
#include "ConfigMgr.hpp"
#include "base/Singleton.hpp"
#include "network/Socket.hpp"
#include "login/LoginActuator.hpp"

namespace EIM {

void GlobalDispener::init() {
    Edc::ConfigMgr& stConfigMgr = Edc::ConfigMgr::instance();
    const std::string& strIp = stConfigMgr.get_value("ip");
    int iPort = stConfigMgr.get_ivalue("port");
    m_oServer = std::move( Edc::Socket( strIp, iPort ) );
    m_oEPollMgr.register_event( EPOLLIN | EPOLLET, m_oServer );

    // TODO 执行器初始化
    LoginActuator::instance().init();
}

}
