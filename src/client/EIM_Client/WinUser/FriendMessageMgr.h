#ifndef FRIENDMESSAGEMGR_H
#define FRIENDMESSAGEMGR_H

#include "Base/Singleton.hpp"
#include "cs_friend.pb.h"

class FriendMessageMgr : public Edc::Singleton<FriendMessageMgr>
{
public:
    FriendMessageMgr();

    // 处理添加好友结果
    void handle_add_friend_result( const cs::CSAddFriendRes& oRes );
    // 处理好友通知
    void handle_add_friend_notify( const cs::CSAddFriendNodify& oRes );
    // 处理同意添加好友的结果
    void handle_respon_add_friend( const cs::CSResponAddRes& oRes );
};

#endif // FRIENDMESSAGEMGR_H
