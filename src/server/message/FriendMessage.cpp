/*
    > File Name: FriendMessage.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月30日 星期二 16时05分34秒
*/

#include "FriendMessage.hpp"
#include "User.hpp"

namespace message {

void AddFriendMessage::process_message( EIMStruct::User& user ) {
    //TODO 读取全局用户表获得对应的请求用户
    EIMStruct::User ReqUser;
    //TODO 调用消息处理器发送好友请求通知
}

void DelFriendMessage::process_message( EIMStruct::User& user ) {
    user.delete_friend( m_account );
}

void AddFriendSuccessMessage::process_message( EIMStruct::User& user ) {
    //TODO 读取全局用户表获得对应的请求用户
    EIMStruct::User ReqUser;
    //建立好友关系
    user.add_firend( ReqUser );
}

}
