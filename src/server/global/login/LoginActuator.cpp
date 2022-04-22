/*
    > File Name: LoginActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月25日 星期二 18时02分15秒
*/

#include "LoginActuator.hpp"
#include "BaseActuator.hpp"
#include "base_message.pb.h"
#include "cs_enum.pb.h"
#include "cs_friend.pb.h"
#include "ss_enum.pb.h"
#include "cs_login.pb.h"
#include "ss_login.pb.h"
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

void LoginActuator::handle_client_request(uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID) 
{
    switch ( uMessageID ) {
        case cs::CS_REGISTER_REQ: //注册请求
            LoginMgr::instance().handle_register_req( 
                    uSeqID, ullSocketID, 
                    dynamic_cast<const cs::CSRegisterReq&>( oCSReq ) );
            break;
        case cs::CS_LOGIN_REQ: //登录请求
            LoginMgr::instance().handle_login_req(
                    uSeqID, ullSocketID, 
                    dynamic_cast<const cs::CSLoginReq&>( oCSReq ) );
            break;
        case cs::CS_QUERY_FRIEND_LIST_REQ : //查询用户好友列表
            LoginMgr::instance().hanle_query_friend_req( ullSocketID, uSeqID, (const cs::CSQueryFriendListReq&)oCSReq );
            break;
        default:
            LOG_ERR( "The message does not belong to the client login module, message id : %u", uMessageID );
            break;
    }
}

void LoginActuator::handle_server_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSRes, uint64_t ullSocketID )
{
    switch ( uMessageID ) {
        case ss::SS_LOGIN_RES : 
            LoginMgr::instance().handle_login_res( uSeqID, (ss::SSLoginRes&)oCSRes );
            break;
        case ss::SS_LOGOUT_RES :  
            LoginMgr::instance().handle_logout_res( uSeqID, ullSocketID, (ss::SSLogoutRes&)oCSRes );
            break;
        default : 
            LOG_ERR( "The message does not belong to the server login module, message id : %u", uMessageID );
            break;
    }
}

void LoginActuator::handle_server_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSRes, uint64_t ullSocketID )
{
    switch ( uMessageID ) {
        case ss::SS_LOGOUT_REQ :  
            LoginMgr::instance().handle_logout_req( uSeqID, ullSocketID, (ss::SSLogoutReq&)oCSRes );
            break;
        default : 
            LOG_ERR( "The message does not belong to the server login module, message id : %u", uMessageID );
            break;
    }
}

}
