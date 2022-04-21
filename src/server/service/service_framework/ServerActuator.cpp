/*
    > File Name: ServerActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月06日 星期三 15时22分52秒
*/

#include "ServerActuator.hpp"
#include "BaseActuator.hpp"
#include "log/LogMgr.hpp"
#include "ss_database.pb.h"
#include "ss_enum.pb.h"
#include "GlobalConnect.hpp"
#include "ss_server.pb.h"
#include "MessageMgr.hpp"
#include "ServiceDispenser.hpp"
#include "ServiceDBMgr.hpp"

namespace Service {

ServerActuator::ServerActuator() : Edc::BaseActuator(ServiceDispenser::instance(), "ServerActuator") {  }

void ServerActuator::handle_server_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID )
{
    switch ( uMessageID ) {
        case ss::SS_REGIST_SERVER_RES :
            GlobalConnect::instance().hanle_register_server( ( const ss::SSRegisterServerRes& )oCSReq );
            break;
        case ss::SS_UPDATE_USER_RES :
            ServiceDBMgr::instance().handle_save_user_res( (const ss::SSUpdateUserRes&)oCSReq );
            break;
        default : 
            LOG_ERR( "[%s] : Message ids are not supported, message id : %u", m_strName.c_str(), uMessageID );
            break;
    }
}

void ServerActuator::handle_server_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID )
{
    switch ( uMessageID ) {
        case ss::SS_FORWARD_REQ:
            MessageMgr::instance().handle_message( (baseproto::UserMessage&)oCSReq );
            break;
        default : 
            LOG_ERR( "[%s] : Message ids are not supported, message id : %u", m_strName.c_str(), uMessageID );
            break;
    }
}

void ServerActuator::init() {
    //初始化各模块
    GlobalConnect::instance().init();
    ServiceDBMgr::instance().init();
    
    // 最后对global发起连接
    GlobalConnect::instance().connect_to_global();
}

}
