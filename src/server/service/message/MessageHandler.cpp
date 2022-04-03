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

namespace Service {

#define oMsgMgr Edc::Singleton<Edc::BaseMsgMgr>::instance()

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
    cs::CSChatInfoNodify oCSNotify;
    oCSNotify.set_channel( cs::CHANNEL_TYPE_PRIVATE );
    oCSNotify.set_allocated_messagebody( &oMsg ); //使用传入的消息体, 避免拷贝, 提高效率
    oMsgMgr.send_notify( oUser.get_socketid(), cs::CS_CHAT_INFO_NODIFY, oCSNotify );
    oCSNotify.release_messagebody(); //释放消息体, 避免二次释放
}

}
