/*
    > File Name: ChatInfo.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月26日 星期五 18时20分17秒
*/

#include "ChatInfo.hpp"
#include <algorithm>
#include <cstdint>
#include <cstring>

namespace EIMStruct {

ChatInfo::ChatInfo( cs::CSChatInfo& content ):m_account( content.account() ), m_sendTime( content.sendtime() ) {
    m_chatContent.m_type = content.chatcontent().type();
    auto csData = content.chatcontent().data();
    if ( csData.size() > ChatContent::MAX_CONTENT_LENGTH ) {
        //TODO 抛异常 ： 内容过长
    }
    uint16_t minBlock = std::min( 
            ChatContent::MAX_CONTENT_LENGTH * sizeof( uint8_t ), 
            csData.size()
    );
    memcpy( csData.data(), m_chatContent.m_data.data(), minBlock );
}

ChatInfo::ChatInfo( std::wstring& chatText, uint32_t account, uint64_t sendTime ) 
    :m_account( account ), m_sendTime( sendTime ) {
    if ( chatText.size() * sizeof( wchar_t ) > ChatContent::MAX_CONTENT_LENGTH ) {
        //TODO 抛异常 ： 内容过长
    }
    uint16_t minBlock = std::min( 
            ChatContent::MAX_CONTENT_LENGTH * sizeof( uint8_t ), 
            chatText.size() * sizeof( wchar_t )
    );
    memcpy( chatText.data(), m_chatContent.m_data.data(), minBlock );
}

}
