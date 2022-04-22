#ifndef CHATMESSAGEMGR_H
#define CHATMESSAGEMGR_H

#include "Base/Singleton.hpp"
#include "cs_friend.pb.h"

class ChatMessageMgr : public Edc::Singleton<ChatMessageMgr>
{
public:
    ChatMessageMgr();

    void handle_query_username( const cs::CSQueryUserNameRes& oRes );
};

#endif // CHATMESSAGEMGR_H
