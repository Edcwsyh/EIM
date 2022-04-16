/*
    > File Name: ServiceDispenser.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Sun Apr  3 16:09:00 2022
*/
#include "ServiceDispenser.hpp"
#include "ServerActuator.hpp"
#include "LoginActuator.hpp"
#include "FriendActuator.hpp"
#include "ChatActuator.hpp"

namespace Service {

void ServiceDispenser::actuator_init() {
    //最后再初始化服务器连接模块
    ServerActuator::instance().init();
    LoginActuator::instance().init();
    FriendActuator::instance().init();
    ChatActuator::instance().init();
}

}
