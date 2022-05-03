/*
    > File Name: MessageHandler.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Sun Apr  3 18:40:48 2022
*/

#include "MessageHandler.hpp"
#include "base/Singleton.hpp"
#include "base_user.pb.h"
#include "base_user_message.pb.h"
#include "cs_chat.pb.h"
#include "User.hpp"
#include "UserMgr.hpp"
#include "BaseMsgMgr.hpp"
#include "base/Singleton.hpp"
#include "cs_enum.pb.h"
#include "ChatMgr.hpp"
#include "FriendMgr.hpp"
#include "log/LogMgr.hpp"

namespace Service {

void handle_private_chat( User& oUser, const baseproto::UserMessage& oMsg, bool bSend ) {
    if ( oUser.get_userid() != oMsg.target() ) {
        LOG_ERR( "%s | The user is inconsistent with the message target, target : %lu", 
            oUser.debug_info().c_str(), oMsg.target() );
        return;
    }
    if ( !oUser.is_friend( oMsg.source() ) ) {
        LOG_ERR( "%s | The two users are not friends, sender : %lu, receiver : %lu", 
            oUser.debug_info().c_str(), oMsg.source(), oMsg.target() );
        return;
    }
    //TODO 此处可优化oMsg的赋值流程, 减少一次拷贝
    if ( bSend ) {
        ChatMgr::instance().handle_notify_chat_message( oUser, oMsg );
    }
}

void handle_add_friend( User& oUser, const baseproto::UserMessage& oMsg, bool bSend ) {
    oUser.add_friend_verify_info( oMsg );
    baseproto::UserInfo oPBUser;
    if ( oMsg.extradata().empty() ) {
        LOG_WAR( "%s | Extra data is null!, message : { %s }", 
            oUser.debug_info().c_str(), oMsg.ShortDebugString().c_str() );
    } else {
        oPBUser.ParseFromString( oMsg.extradata() );
    }
    if ( bSend ) {
        FriendMgr::instance().notify_friend_add( oUser, oPBUser, oMsg.content() );
    }
}

//处理通知好友删除
void handle_del_friend( User& oUser, const baseproto::UserMessage& oMsg, bool bSend ) {
    oUser.delete_friend( oMsg.source() );
    if ( bSend ) {
        FriendMgr::instance().notify_friend_del( oUser, oMsg.source() );
    }
}

//添加好友结果
void handle_add_friend_reply( User& oUser, const baseproto::UserMessage& oMsg, bool bSend ) {
    if ( oMsg.extradata().empty() ) {
        if ( bSend ) {
            FriendMgr::instance().notify_add_friend_res( oUser, nullptr, false );
        }
    } else {
        baseproto::UserInfo oPBUser;
        oPBUser.ParseFromString( oMsg.extradata() );
        oUser.add_friend( oPBUser.userid() );
        LOG_INFO( "%s | Add friend : %s", oPBUser.ShortDebugString().c_str() );
        if ( bSend ) {
            FriendMgr::instance().notify_add_friend_res( oUser, &oPBUser, true );
        }
    }
}

}
