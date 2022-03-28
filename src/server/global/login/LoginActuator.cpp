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

void LoginActuator::handle_message( const baseproto::DataHead& oCSHead, const BaseProtocol& oCSReq, Edc::Socket& socket ) {
    try {
        uint32_t uProtocolType = get_protocol_type( oCSHead.megid() );
        switch ( uProtocolType ) {
            case Edc::BaseActuator::ENM_TYPE_CLIENT_REQUEST : 
                handle_request( oCSHead.seqid(), oCSHead.megid(), oCSReq, socket );
                break;
            case Edc::BaseActuator::ENM_TYPE_SERVER_RESULT :
                handle_back_package( oCSHead.seqid(), oCSHead.megid(), oCSReq, GlobalMsgMgr::instance().get_socket_id( socket ) );
            default : 
                throw EdcLogException(
                    LoginError::ERROR_REFUSED_PROTOCOL_TYPE, 
                    "Refuse to process this type of protocol, protocol type : %u, message id : %u", 
                    uProtocolType, oCSHead.megid()
                );
        }
    } catch ( Edc::BaseException& e ) {
        //此处的终止异常将被当作日志异常处理
        BASE_LOG_ERR( "Error code : %ld : %s", e.get_error_code(), e.what() );
    } catch ( std::exception& e ) {
        LOG_ERR( "System exception : %s", e.what() );
    }
}

void LoginActuator::handle_request(uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, Edc::Socket& socket) {
    uint64_t uSocketID = GlobalMsgMgr::instance().get_socket_id( socket );
    switch ( uMessageID ) {
        case cs::CS_REGISTER_REQ: //注册请求
            LoginMgr::instance().handle_register_req( 
                    uSeqID, uSocketID, 
                    dynamic_cast<const cs::CSRegisterReq&>( oCSReq ) );
            break;
        case cs::CS_LOGIN_REQ: //登录请求
            LoginMgr::instance().handle_login_req(
                    uSeqID, uSocketID, 
                    dynamic_cast<const cs::CSLoginReq&>( oCSReq ) );
            break;
        case cs::CS_LOGOUT_REQ: //退出登录请求
            LoginMgr::instance().handle_logout_req(
                    uSeqID, uSocketID, 
                    dynamic_cast<const cs::CSLogoutReq&>( oCSReq ) );
            break;
        default:
            LOG_ERR( "The message does not belong to the client login module, message id : %u", uMessageID );
            break;
    }
}

void LoginActuator::handle_back_package( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSRes, uint32_t ullSocketID )
{
    switch ( uMessageID ) {
        case ss::SS_LOGIN_RES : 
            LoginMgr::instance().handle_login_res( uSeqID, dynamic_cast<const ss::SSLoginRes&>(oCSRes) );
            break;
        case ss::SS_LOGOUT_RES : 
            LoginMgr::instance().handle_logout_res( uSeqID, dynamic_cast<const ss::SSLogoutRes&>(oCSRes) );
            break;
        default : 
            LOG_ERR( "The message does not belong to the server login module, message id : %u", uMessageID );
            break;
    }
}

}
