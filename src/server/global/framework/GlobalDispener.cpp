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
#include "server/ServerActuator.hpp"
#include "framework/GlobalServerMgr.hpp"

namespace EIM {

void GlobalDispener::system_manager_init() {
    GlobalServerMgr::instance().init();
}

void GlobalDispener::actuator_init() {
    LoginActuator::instance().init(); //登录模块初始化
    ServerActuator::instance().init(); //服务器管理初始化
}

}
