/*
    > File Name: LoginActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月13日 星期三 14时24分10秒
*/

#include "LoginMgr.hpp"
#include "LoginActuator.hpp"
#include "UserMgr.hpp"
#include "ss_database.pb.h"
#include "ss_enum.pb.h"
#include "ss_login.pb.h"
#include "ServiceDispenser.hpp"

namespace Service {

LoginActuator::LoginActuator() : Edc::BaseActuator( ServiceDispenser::instance(), "FriendActuator" ) {  }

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
        default : 
            LOG_ERR( "[%s] : Message ids are not supported, message id : %u", m_strName.c_str(), uMessageID );
            break;
    }
}

void LoginActuator::handle_client_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID )
{
    switch ( uMessageID ) {
        default : 
            LOG_ERR( "[%s] : Message ids are not supported, message id : %u", m_strName.c_str(), uMessageID );
            break;
    }
}

}
