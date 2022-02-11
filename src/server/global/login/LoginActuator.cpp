/*
    > File Name: LoginActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月25日 星期二 18时02分15秒
*/

#include "LoginActuator.hpp"
#include "cs_enum.pb.h"
#include "cs_login.pb.h"
#include "exception/EdcBaseException.hpp"
#include "exception/LogException.hpp"
#include "framework/GlobalDispener.hpp"
#include "login/LoginMgr.hpp"
#include "network/Socket.hpp"
#include "framework/GlobalMsgMgr.hpp"
#include "user/GlobalUserMgr.hpp"
#include <cstdint>
#include <exception>

namespace EIM {

LoginActuator::LoginActuator() : Edc::BaseActuator( GlobalDispener::instance(), "LoginActuator" ) { }

void LoginActuator::init() {
    //TODO Manager Init
    LoginMgr::instance().init();
}

void LoginActuator::handle_message( uint32_t uSeqID, uint32_t uMessageID, BaseProtocol& oCSReq, BaseProtocol& oCSRes, Edc::Socket& socket ) {
    try {
        handle_request( uSeqID, uMessageID, oCSReq, oCSRes, socket );
    } catch ( Edc::BaseException& e ) {
        //此处的终止异常将被当作日志异常处理
        LOG_ERR( "EdcLib exception : %s", e.what() );
    } catch ( std::exception& e ) {
        LOG_ERR( "System exception : %s", e.what() );
    }
}

void LoginActuator::handle_request(uint32_t uSeqID, uint32_t uMessageID, BaseProtocol& oCSReq, BaseProtocol& oCSRes, Edc::Socket& socket) {
    uint64_t uSocketID = GlobalMsgMgr::instance().get_socket_id( socket );
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_socketid( uSocketID );
    switch ( uMessageID ) {
        case cs::CS_REGISTER_REQ: //注册请求
            LoginMgr::instance().handle_register_req( 
                    uSeqID, GlobalMsgMgr::instance().get_socket_id( socket ), 
                    dynamic_cast<const cs::CSRegisterReq&>( oCSReq ), dynamic_cast<cs::CSRegisterRes&>( oCSRes ) );
            break;
        case cs::CS_LOGIN_REQ: //登录请求
            LoginMgr::instance().handle_login_req(
                    uSeqID, GlobalMsgMgr::instance().get_socket_id( socket ), 
                    dynamic_cast<const cs::CSLoginReq&>( oCSReq ), dynamic_cast<cs::CSLoginRes&>( oCSRes ) );
            break;
        case cs::CS_LOGOUT_REQ: //退出登录请求
            LoginMgr::instance().handle_logout_req(
                    pUser, uSeqID, 
                    dynamic_cast<const cs::CSLogoutReq&>( oCSReq ), dynamic_cast<cs::CSLogoutRes&>( oCSRes ) );
            break;
        default:
            LOG_ERR( "The message does not belong to the login module, message id : %u", uMessageID );
            break;
    }
}

}
