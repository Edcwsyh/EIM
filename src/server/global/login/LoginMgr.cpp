/*
    > File Name: LoginMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月26日 星期三 14时38分33秒
*/

#include "LoginActuator.hpp"
#include "LoginMgr.hpp"
#include "cs_enum.pb.h"
#include "cs_login.pb.h"
#include <functional>
#include <google/protobuf/message.h>

namespace EIM {

void LoginMgr::init() {
    LoginActuator& oActuator = LoginActuator::instance();
    //TODO 注册请求函数
    oActuator.register_message( cs::CS_REGISTER_REQ, new cs::CSRegisterReq, new cs::CSRegisterRes, true);
    oActuator.register_message( cs::CS_LOGIN_REQ, new cs::CSLoginReq, new cs::CSLoginRes, true);
    oActuator.register_message( cs::CS_LOGOUT_REQ, new cs::CSLogoutReq, new cs::CSLogoutRes, true);
}

//注册请求
void LoginMgr::handle_register_req( const cs::CSRegisterReq& stReq, cs::CSRegisterRes& stRes ) {
    //TODO 请求database进程新增用户
    std::cout << "handle register request" << std::endl;
    stRes.set_error(0);
}

//登录请求
void LoginMgr::handle_login_req( const cs::CSLoginReq& stReq, cs::CSLoginRes& stRes ) {
    //TODO 为用户分配一个server进程并请求到该server进行登录
    std::cout << "handle login request" << std::endl;
    stRes.set_error(0);
}

//登出请求
void LoginMgr::handle_logout_req( const cs::CSLogoutReq& stReq, cs::CSLogoutRes& stRes ) {
    //TODO 通知server进程删除用户
    std::cout << "handle logout request" << std::endl;
    stRes.set_error(0);
}

}
