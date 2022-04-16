/*
    > File Name: chat/ChatMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月16日 星期六 14时01分19秒
*/

#include "ChatMgr.hpp"
#include "User.hpp"
#include "base_user_message.pb.h"
#include "cs_chat.pb.h"
#include "ExceptionTools.h"
#include "ServiceMsgMgr.h"
#include "cs_enum.pb.h"
#include "UserMgr.hpp"
#include "log/LogMgr.hpp"
#include "ChatActuator.hpp"
#include <algorithm>
#include <memory>

namespace Service {

void ChatMgr::init() {
    auto& oActuator = ChatActuator::instance();
    oActuator.register_message( cs::CS_SEND_CHAT_INFO_REQ, std::make_unique<cs::CSSendChatInfoReq>() );
}

void ChatMgr::handle_send_chat_info_req( User& oUser, uint64_t uSeqID, cs::CSSendChatInfoReq& oReq ) {
    cs::CSSendChatInfoRes oRes;
    int iRet = 0;
    exception_hanle(
        iRet, 
        proc_send_chat_info( oUser, oReq, oRes )
    );
    oRes.set_error( iRet );
    oMsgMgr.send_message( oUser.get_socketid(), cs::CS_SEND_CHAT_INFO_RES, uSeqID, oRes );
}

// 聊天请求发送实体
int ChatMgr::proc_send_chat_info( User& oUser, cs::CSSendChatInfoReq& oReq, cs::CSSendChatInfoRes& oRes ) {
    if ( verify_send_chat_info( oUser, oReq.messagebody() ) ) {
        return -1;
    }
    switch ( oReq.channel() ) {
        case cs::CHANNEL_TYPE_GROUP :
            return proc_send_group_chat_req( oUser, oReq, oRes );
            break;
        case cs::CHANNEL_TYPE_PRIVATE :
            return proc_send_private_chat_req( oUser, oReq, oRes );
            break;
        default :
            LOG_ERR( "Unknown channel : %u", oReq.channel() );
            return -1;
    }
}


// 处理发送私聊
int ChatMgr::proc_send_private_chat_req( User& oUser, cs::CSSendChatInfoReq& oReq, cs::CSSendChatInfoRes& oRes ) 
{
    User* pUser = UserMgr::instance().get_user_by_id( oReq.messagebody().target() );
    if ( pUser ) {
        // 若用户在本进程
        // 验证是否为好友关系
        if ( UserMgr::instance().is_friend( oUser.get_userid(), oReq.messagebody().target() ) ) {
            LOG_ERR( "The two users are not friends, user1 : %lu, user2 : %lu", 
                oUser.get_userid(), oReq.messagebody().target() );
            return -1;
        }
        //下发聊天消息通知
        handle_notify_chat_message( *pUser, cs::CHANNEL_TYPE_PRIVATE, oReq.release_messagebody() );
    } else {
        // 用户未在线或不在本进程
        LOG_ERR( "Offline messages are not supported" );
        return -1;
    }
    return 0;
}

// 处理发送群聊
int ChatMgr::proc_send_group_chat_req( User& oUser, cs::CSSendChatInfoReq& oReq, cs::CSSendChatInfoRes& oRes ) {
    LOG_ERR( "Group messaging is not currently supported" );
    return -1;
}


bool ChatMgr::verify_send_chat_info( User& oUser, const baseproto::UserMessage& oMessage ) {
    // 验证消息来源
    if ( oUser.get_userid() != oMessage.source() ) {
        LOG_ERR( "Message source authentication failed, correct id : %lu, client id : %lu", 
            oUser.get_userid(), oMessage.source() );
        return false;
    }
    // 验证消息类型
    if ( oMessage.messagetype() != baseproto::UserMessage::USER_MSG_TEXT_CHAT ) {
        LOG_ERR( "Message type validation failed, client type : %lu", oMessage.messagetype() );
        return false;
    }
    return true;
}

// 下发聊天消息通知
void ChatMgr::handle_notify_chat_message( User& oUser, uint32_t uChannel, const baseproto::UserMessage& oMessage ) 
{
    cs::CSChatInfoNodify oNotify;
    oNotify.set_channel( uChannel );
    auto *pMessage = oNotify.mutable_messagebody();
    if ( !pMessage ) {
        LOG_ERR( "Protobuf exception" );
        return;
    }
    *pMessage = oMessage;
    oMsgMgr.send_notify( oUser.get_socketid(), cs::CS_CHAT_INFO_NODIFY, oNotify );
}

// 下发聊天消息通知
void ChatMgr::handle_notify_chat_message( User& oUser, uint32_t uChannel,  baseproto::UserMessage* oMessage ) {
    cs::CSChatInfoNodify oNotify;
    oNotify.set_channel( uChannel );
    oNotify.set_allocated_messagebody( oMessage );
    oMsgMgr.send_notify( oUser.get_socketid(), cs::CS_CHAT_INFO_NODIFY, oNotify );

}

}
