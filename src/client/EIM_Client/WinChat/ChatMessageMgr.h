#ifndef CHATMESSAGEMGR_H
#define CHATMESSAGEMGR_H

#include "Base/Singleton.hpp"
#include "cs_friend.pb.h"
#include "cs_chat.pb.h"

class ChatMessageMgr : public Edc::Singleton<ChatMessageMgr>
{
public:
    ChatMessageMgr();

    void handle_query_username( const cs::CSQueryUserNameRes& oRes );

    void handle_chat_notify( const cs::CSChatInfoNodify& oRes );

    void handle_chat_result( const cs::CSSendChatInfoRes& oRes );
};

#endif // CHATMESSAGEMGR_H
