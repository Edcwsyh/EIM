/*
    > File Name: MessageMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Sun Apr  3 18:08:28 2022
*/

#include "MessageMgr.hpp"
#include "base_user.pb.h"
#include "log/LogMgr.hpp"
#include "base_user_message.pb.h"
#include "UserMgr.hpp"
#include "MessageHandler.hpp"
#include "ServerActuator.hpp"
#include "ss_enum.pb.h"
#include <functional>
#include <memory>

typedef baseproto::UserMessage PBMessage;

namespace Service {

//初始化
void MessageMgr::init() {
    register_func( PBMessage::USER_MSG_DEL_FRIEND, handle_del_friend );
    register_func( PBMessage::USER_MSG_ADD_FRIEND_REQ, handle_add_friend );
    register_func( PBMessage::USER_MSG_PRIVATE_CHAT, handle_private_chat );
    register_func( PBMessage::USER_MSG_ADD_FRIEND_RES, handle_add_friend_reply );
    ServerActuator::instance().register_message( ss::SS_FORWARD_REQ, std::make_unique<baseproto::UserMessage>() );
}

//注册消息处理函数
void MessageMgr::register_func( uint32_t uMessageType, Func&& oFunc ) {
    auto oInsertRes = m_oFuncMap.emplace( uMessageType, std::move( oFunc ) );
    if ( !oInsertRes.second ) {
        LOG_ERR( "A registered message handler has collided, message type : %u", uMessageType );
    }
    LOG_INFO( "register message handle func success, message id : %u", uMessageType );
}

void MessageMgr::handle_message( const baseproto::UserMessage& oMsg, bool bSend ) {
    switch ( oMsg.messagetype() ) {
        case baseproto::UserMessage::USER_MSG_GROUP_CHAT:
        case baseproto::UserMessage::USER_MSG_JOIN_GROUP:
            LOG_ERR( "Processing of the message is not supported, message type : %u", 
                oMsg.messagetype() );
            break;
        default:
            break;
    }
    User* pUser = UserMgr::instance().get_user_by_id( oMsg.target() );
    if ( !pUser ) {
        LOG_ERR( "User not found, user id : %lu", oMsg.target() );
        return;
    }
    handle_user_message( *pUser, oMsg, bSend );
}

void MessageMgr::handle_user_message( User& oUser, const baseproto::UserMessage& oMsg, bool bSend ) {
    // 根据消息类型找到对应的处理函数
    auto oTarget = m_oFuncMap.find( oMsg.messagetype() );
    if ( oTarget == m_oFuncMap.end() ) {
        LOG_ERR( "No message handler found, message type : %u", oMsg.messagetype() );
        return;
    }
    // 调用函数处理消息
    oTarget->second( oUser, oMsg, bSend );
}

}
