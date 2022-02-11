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
#include "user/GlobalUser.hpp"
#include "user/GlobalUserMgr.hpp"
#include "framework/GlobalMsgMgr.hpp"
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
void LoginMgr::handle_register_req( uint32_t uSeqID, uint64_t ullSocketID, const cs::CSRegisterReq& stReq, cs::CSRegisterRes& stRes ) 
{
    //先判断账号是否重复注册
    int iRet = proc_register( stReq, stRes );
    stRes.set_error( iRet );
    GlobalMsgMgr::instance().send_message( ullSocketID, cs::CS_REGISTER_RES, uSeqID, stRes ); //发送数据
}

//登录请求
void LoginMgr::handle_login_req( uint32_t uSeqID, uint64_t ullSocketID, const cs::CSLoginReq& stReq, cs::CSLoginRes& stRes ) {
    //TODO 为用户分配一个server进程并请求到该server进行登录
    std::cout << "handle login request" << std::endl;
    stRes.set_error(0);
}

//登出请求
void LoginMgr::handle_logout_req( GlobalUser* pUser, uint32_t uSeqID, const cs::CSLogoutReq& stReq, cs::CSLogoutRes& stRes ) {
    //TODO 通知server进程删除用户
    std::cout << "handle logout request" << std::endl;
    stRes.set_error(0);
}

//处理注册请求
int LoginMgr::proc_register( const cs::CSRegisterReq& oCSReq, cs::CSRegisterRes& oCSRes ) {
    return 0;
}

}
