/*
    > File Name: ChatMessage.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月30日 星期二 16时53分28秒
*/

#include "ChatMessage.hpp"
#include "User.hpp"
#include "cs_chat.pb.h"
#include "EIMException.hpp"

namespace message {

//处理私聊消息
void PrivateChatMessage::process_message( EIMStruct::User& user ) {
    cs::CSChatInfo pbChatInfo;
    pbChatInfo.set_account( m_account );
    cs::CSChatContent* pbChatContent = pbChatInfo.mutable_chatcontent();
    if ( nullptr == pbChatContent ) {
        throw EIMLogException( "message", "Failed to populate the protocol, user id : %u", user.get_id() );
    }
    //TODO 调用聊天消息发送模块发送消息
}

}
