/*
    > File Name: GlobalDispener.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月25日 星期二 17时15分48秒
*/

#include "GlobalDispener.hpp"
#include "ConfigMgr.hpp"
#include "network/Socket.hpp"

namespace EIM {

void GlobalDispener::init() {
    Edc::ConfigMgr& stConfigMgr = Edc::ConfigMgr::instance();
    const std::string& strIp = stConfigMgr.get_value("ip");
    int iPort = stConfigMgr.get_ivalue("port");
    m_oServer = std::move( Edc::Socket( strIp, iPort ) );
    base_init(); //最后需调用base_init TODO 待优化
}

}
