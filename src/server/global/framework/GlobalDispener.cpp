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

void GlobalDispener::actuator_init() {
    LoginActuator::instance().init(); //登录模块初始化
}

}
