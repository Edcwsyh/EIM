/*
    > File Name: ChatInfo.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月26日 星期五 17时39分13秒
*/

#ifndef __CHATINFO_EDC__
#define __CHATINFO_EDC__

#include "cs_chat.pb.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <utility>

namespace EIMStruct{


struct ChatContent {
    //单条消息的内容限制
    static constexpr uint16_t MAX_CONTENT_LENGTH = 256;
    //
    typedef std::array<uint8_t, MAX_CONTENT_LENGTH> Data;

    //消息类型
    uint8_t m_type;
    //消息数据
    Data m_data;
};

class ChatInfo{
//Member Variables
private:
    //聊天内容
    ChatContent m_chatContent;
    //消息发送者
    uint32_t m_account ;
    //消息发送时间
    uint64_t m_sendTime;

    
//Static Member Variables
private:
    
//Member Function
public:
    ChatInfo() = default;
    ~ChatInfo() = default;

    ChatInfo( std::wstring& chatText, uint32_t account, uint64_t sendTime );

    ChatContent& get_content() noexcept { return m_chatContent; };
    uint32_t get_account() const noexcept { return m_account; };
    uint64_t get_send_time() const noexcept { return m_sendTime; };

    void set_content( ChatContent&& content ) noexcept { m_chatContent = std::move( content ); };
    void set_account( uint32_t account ) noexcept { m_account = account; };
    void set_send_time( uint32_t sendTime ) noexcept { m_sendTime = sendTime; };

    //协议转换
    cs::CSChatInfo to_protobuf() const;
    ChatInfo( cs::CSChatInfo& chatInfo );

//Static Member Function
public:
    
};

inline cs::CSChatInfo ChatInfo::to_protobuf() const {
    cs::CSChatInfo chatInfo;
    chatInfo.set_account( m_account );
    chatInfo.set_sendtime( m_sendTime );
    cs::CSChatContent* pChatContent = chatInfo.mutable_chatcontent();
    if ( nullptr == pChatContent )
    {
        //TODO 抛异常 : protobuf错误
    }
    pChatContent->set_type( m_chatContent.m_type );
    pChatContent->set_data( m_chatContent.m_data.data(), ChatContent::MAX_CONTENT_LENGTH );
    return std::move( chatInfo );
}

}

#endif
