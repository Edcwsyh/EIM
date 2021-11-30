/*
    > File Name: FriendMessage.hpp 好友相关离线消息
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月30日 星期二 15时54分28秒
*/

#ifndef __ADDFRIENDMESSAGE_EDC__
#define __ADDFRIENDMESSAGE_EDC__

#include "BaseMessage.hpp"
#include <cstdint>

namespace message {

//添加好友消息
class AddFriendMessage : public BaseMessage {
//Member Variables
private:
    
//Static Member Variables
private:
    
//Member Function
public:
    AddFriendMessage() = delete;
    AddFriendMessage( uint32_t account ) : BaseMessage( account ) {}
    explicit AddFriendMessage( AddFriendMessage& obj ) = default;
    virtual ~AddFriendMessage() = default;

    AddFriendMessage& operator=( AddFriendMessage& obj ) = default;

    virtual void process_message(EIMStruct::User &user);
//Static Member Function
public:
    
};

//删除好友消息
class DelFriendMessage : public BaseMessage {
//Member Variables
private:
    
//Static Member Variables
private:
    
//Member Function
public:
    DelFriendMessage() = delete;
    DelFriendMessage( uint32_t account ) : BaseMessage( account ) {}
    explicit DelFriendMessage( DelFriendMessage& obj ) = default;
    virtual ~DelFriendMessage() = default;

    DelFriendMessage& operator=( DelFriendMessage& obj ) = default;

    virtual void process_message(EIMStruct::User &user);
//Static Member Function
public:
    
};

//添加好友成功消息
class AddFriendSuccessMessage : public BaseMessage {
//Member Variables
private:
    
//Static Member Variables
private:
    
//Member Function
public:
    AddFriendSuccessMessage() = delete;
    AddFriendSuccessMessage( uint32_t account ) : BaseMessage( account ) {}
    explicit AddFriendSuccessMessage( AddFriendSuccessMessage& obj ) = default;
    virtual ~AddFriendSuccessMessage() = default;

    AddFriendSuccessMessage& operator=( AddFriendSuccessMessage& obj ) = default;

    virtual void process_message(EIMStruct::User &user);
//Static Member Function
public:
    
};

}
#endif
