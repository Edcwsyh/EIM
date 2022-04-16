/*
    > File Name: MessageHandler.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Sun Apr  3 18:40:48 2022
*/

#include "MessageHandler.hpp"
#include "base/Singleton.hpp"
#include "cs_chat.pb.h"
#include "User.hpp"
#include "UserMgr.hpp"
#include "BaseMsgMgr.hpp"
#include "base/Singleton.hpp"
#include "cs_enum.pb.h"
#include "ChatMgr.hpp"

namespace Service {

void hanle_private_chat( User& oUser, baseproto::UserMessage& oMsg ) {
    if ( oUser.get_userid() != oMsg.target() ) {
        LOG_ERR( "%s | The user is inconsistent with the message target, target : %lu", 
            oUser.debug_info().c_str(), oMsg.target() );
        return;
    }
    if ( UserMgr::instance().is_friend( oMsg.source(), oMsg.target() ) ) {
        LOG_ERR( "%s | The two users are not friends, sender : %lu, receiver : %lu", 
            oUser.debug_info().c_str(), oMsg.source(), oMsg.target() );
        return;
    }
    //TODO 此处可优化oMsg的赋值流程, 减少一次拷贝
    ChatMgr::instance().handle_notify_chat_message( oUser, oMsg );
}

}
