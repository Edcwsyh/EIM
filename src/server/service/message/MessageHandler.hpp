/*
    > File Name: MessageHandler.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Sun Apr  3 18:36:07 2022
*/

#ifndef __MESSAGEHANDLER_EDC__
#define __MESSAGEHANDLER_EDC__

namespace baseproto {

class UserMessage;

}

namespace Service {

class User;

//处理私聊消息
void handle_private_chat( User& oUser, const baseproto::UserMessage& oMsg, bool bSend );

//处理好友添加消息
void handle_add_friend( User& oUser, const baseproto::UserMessage& oMsg, bool bSend );

//处理通知好友删除
void handle_del_friend( User& oUser, const baseproto::UserMessage& oMsg, bool bSend );

//添加好友结果
void handle_add_friend_reply( User& oUser, const baseproto::UserMessage& oMsg, bool bSend );

}
#endif
