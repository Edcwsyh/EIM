/*
    > File Name: LoginActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月13日 星期三 14时24分10秒
*/

#include "LoginMgr.hpp"
#include "LoginActuator.hpp"
#include "UserMgr.hpp"
#include "cs_enum.pb.h"
#include "cs_login.pb.h"
#include "log/LogMgr.hpp"
#include "ss_database.pb.h"
#include "ss_enum.pb.h"
#include "ss_login.pb.h"
#include "ServiceDispenser.hpp"
#include "ServiceMsgMgr.h"

namespace Service {

LoginActuator::LoginActuator() : Edc::BaseActuator( ServiceDispenser::instance(), "LoginActuator" ) {  }

void LoginActuator::init() {
    LoginMgr::instance().init();
}

void LoginActuator::handle_server_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID )
{
    switch ( uMessageID ) {
        //查询单个用户请求
        case ss::SS_QUERY_SINGLE_USER_RES :
            LoginMgr::instance().handle_query_user( ullSocketID, uSeqID, (ss::SSQuerySingleUserRes&)oCSReq );
            break;
        case ss::SS_LOGOUT_RES:
            LoginMgr::instance().hanlde_sync_user_to_global_res( ( const ss::SSLogoutRes& )oCSReq );
            break;
        default : 
            LOG_ERR( "[%s] : Message ids are not supported, message id : %u", m_strName.c_str(), uMessageID );
            break;
    }
}

void LoginActuator::handle_server_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID )
{
    switch ( uMessageID ) {
        //登录请求
        case ss::SS_LOGIN_REQ :
            LoginMgr::instance().hanle_login_req( ullSocketID, uSeqID, (ss::SSLoginReq&)oCSReq );
            break;
        case ss::SS_LOGOUT_REQ :
            LoginMgr::instance().handle_server_logout_req( uSeqID, (ss::SSLogoutReq&)oCSReq );
            break;
        case ss::SS_LOGOUT_RES :
            LoginMgr::instance().hanlde_sync_user_to_global_res( (ss::SSLogoutRes&)oCSReq );
            break;
        default : 
            LOG_ERR( "[%s] : Message ids are not supported, message id : %u", m_strName.c_str(), uMessageID );
            break;
    }
}

void LoginActuator::handle_client_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID )
{
    User* pUser = UserMgr::instance().get_user_by_socketid( ullSocketID );
    if ( !pUser ) {
        //拦截需要用到User对象的请求
        switch ( uMessageID ) {
            case cs::CS_LOGOUT_REQ :
                LOG_ERR( "User not found, socket id : %lu", ullSocketID );
                return;
            default : 
                break;
        }
    }
    switch ( uMessageID ) {
        case cs::CS_USER_INIT_REQ : //用户初始化
            LoginMgr::instance().handle_user_init_req( ullSocketID, uSeqID, (cs::CSUserInitReq&)oCSReq );
            break;
        case cs::CS_LOGOUT_REQ : //退出登录
            LoginMgr::instance().handle_client_logout_req( *pUser, uSeqID, (cs::CSLogoutReq&)oCSReq );
            break;
        default : 
            LOG_ERR( "[%s] : Message ids are not supported, message id : %u", m_strName.c_str(), uMessageID );
            break;
    }
}

}
