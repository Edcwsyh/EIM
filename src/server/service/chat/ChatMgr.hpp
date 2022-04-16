/*
    > File Name: ChatMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月16日 星期六 13时34分49秒
*/

#ifndef __CHATMGR_EDC__
#define __CHATMGR_EDC__

#include "base/Singleton.hpp"
#include <cstdint>
#include "base_user_message.pb.h"
#include "cs_chat.pb.h"

namespace Service {

class User;

class ChatMgr : public Edc::Singleton<ChatMgr> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    
//Static Member Variables
protected:
    
//Member Function
public:
    ChatMgr() = default;
    ~ChatMgr() = default;
    ChatMgr& operator=( const ChatMgr& ) = default;

    void init();

    // 处理发送聊天请求
    void handle_send_chat_info_req( User& oUser, uint64_t uSeqID, cs::CSSendChatInfoReq& oReq );
    // 聊天请求发送实体
    int proc_send_chat_info( User& oUser, cs::CSSendChatInfoReq& oReq, cs::CSSendChatInfoRes& oRes );
    // 处理发送私聊
    int proc_send_private_chat_req( User& oUser, cs::CSSendChatInfoReq& oReq, cs::CSSendChatInfoRes& oRes );
    // 处理发送群聊
    int proc_send_group_chat_req( User& oUser, cs::CSSendChatInfoReq& oReq, cs::CSSendChatInfoRes& oRes );
    // 验证请求的合法性
    bool verify_send_chat_info( User& oUser, const baseproto::UserMessage& oMessage );
    // 下发聊天消息通知
    void handle_notify_chat_message( User& oUser, uint32_t uChannel, const baseproto::UserMessage& oMessage );
    // 下发聊天消息通知 ( pMessage必须保证不被引用 )
    void handle_notify_chat_message( User& oUser, uint32_t uChannel,  baseproto::UserMessage* pMessage );
//Static Member Function
public:
    
};

}

#endif
