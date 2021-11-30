/*
    > File Name: ChatMessage.hpp 聊天相关的离线消息
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月30日 星期二 16时43分14秒
*/

#ifndef __CHATMESSAGE_EDC__
#define __CHATMESSAGE_EDC__

#include "BaseMessage.hpp"
#include <cstdint>
#include <string>

namespace message {

//私聊离线消息
class PrivateChatMessage : public BaseMessage {
//Member Variables
private:
    std::string m_content;
    uint8_t     m_type;
    
//Static Member Variables
private:
    
//Member Function
public:
    PrivateChatMessage() = delete;
    PrivateChatMessage( uint32_t account ) : BaseMessage( account ) {}
    explicit PrivateChatMessage( PrivateChatMessage& obj ) = default;
    virtual ~PrivateChatMessage() = default;

    PrivateChatMessage& operator=( PrivateChatMessage& obj ) = default;

    virtual void process_message(EIMStruct::User &user);
//Static Member Function
public:
    
};

}
#endif
