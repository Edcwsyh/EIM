/*
    > File Name: ServerActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年03月23日 星期三 13时54分29秒
*/

#include "ServerActuator.hpp"
#include "BaseActuator.hpp"
#include "base_user_message.pb.h"
#include "framework/GlobalDispener.hpp"
#include "framework/GlobalMsgMgr.hpp"
#include "log/LogMgr.hpp"
#include "ss_database.pb.h"
#include "ss_enum.pb.h"
#include "ss_server.pb.h"
#include "service/ServiceMgr.hpp"
#include "ServerMgr.hpp"
#include "database/GlobalDBMgr.hpp"

namespace EIM {

ServerActuator::ServerActuator() : Edc::BaseActuator( GlobalDispener::instance(), "ServerActuator" ) {  }

void ServerActuator::init() {
    LOG_INFO( "%s init start", m_strName.c_str() );
    ServerMgr::instance().init();
    GlobalDBMgr::instance().init();
    ServiceMgr::instance().init();
    LOG_INFO( "%s init end", m_strName.c_str() );
}

void ServerActuator::handle_server_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) 
{
    switch( uMessageID ) {
        //注册服务器
        case ss::SS_REGIST_SERVER_REQ : 
            ServerMgr::instance().handle_register_req( uSeqID, ullSocketID, (const ss::SSRegisterServerReq&)oCSReq );
            break;
        case ss::SS_FORWARD_REQ:
            ServerMgr::instance().hanlde_forward_req( ullSocketID, uSeqID, (baseproto::UserMessage&)oCSReq );
            break;
        case ss::SS_QUERY_USER_NAME_REQ:
            ServiceMgr::instance().handle_query_user_name( ullSocketID, uSeqID, ( ss::SSQueryUserNameReq& ) oCSReq );
            break;
        case ss::SS_SYNC_USER_DATA_REQ:
            ServerMgr::instance().handle_sync_user_data( ullSocketID, uSeqID, (ss::SSSycnUserDataReq&) oCSReq );
            break;
        default : 
            LOG_ERR( "The message does not belong to the client login module, message id : %u", uMessageID );
            break;
    }
}

void ServerActuator::handle_server_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSRes, uint64_t ullSocketID ) 
{
    switch( uMessageID ) {
        case ss::SS_QUERY_ALL_USER_RES : //查询所有用户
            GlobalDBMgr::instance().handle_query_user_res( (const ss::SSQueryAllUserRes&)oCSRes );break;
        case ss::SS_ADD_USER_RES : //新增用户
            GlobalDBMgr::instance().handle_create_user_res( uSeqID, (const ss::SSAddUserRes&)oCSRes ); break;
        case ss::SS_FORWARD_RES:
            
        default : 
            LOG_ERR( "The message does not belong to the server manager module, message id : %u", uMessageID );
            break;
    }
}

void ServerActuator::handle_server_notify( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSRes, uint64_t ullSocketID ) 
{
    switch( uMessageID ) {
        case ss::SS_UPDATE_USER_NOTIFY : //更新用户信息通知
            GlobalDBMgr::instance().handle_updaye_user_notify( (const ss::SSUpdateUserNotify&)oCSRes );break;
        default : 
            LOG_ERR( "The message does not belong to the client login module, message id : %u", uMessageID );
            break;
    }
}


}
