/*
    > File Name: ChatActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月16日 星期六 14时54分00秒
*/

#include "ChatActuator.hpp"
#include "ChatMgr.hpp"
#include "UserMgr.hpp"
#include "cs_chat.pb.h"
#include "cs_enum.pb.h"
#include "log/LogMgr.hpp"
#include "ServiceDispenser.hpp"

namespace Service {

ChatActuator::ChatActuator() : Edc::BaseActuator( ServiceDispenser::instance(), "ChatActuator" ) {  }

void ChatActuator::init() {
    ChatMgr::instance().init();
}

void ChatActuator::handle_client_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) 
{
    User* pUser = UserMgr::instance().get_user_by_socketid( ullSocketID );
    if ( !pUser ) {
        LOG_ERR( "User not found, socket id : %lu", ullSocketID );
        return;
    }
    switch ( uMessageID ) {
        case cs::CS_SEND_CHAT_INFO_REQ :
            ChatMgr::instance().handle_send_chat_info_req( *pUser, uSeqID, (cs::CSSendChatInfoReq&)oCSReq );
            break;
        default :
            LOG_ERR( "[%s] : Message ids are not supported, message id : %u", m_strName.c_str(), uMessageID );
            break;
    }
}

}
