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
    // 处理查询 好友列表结果
    void handle_query_friend_list( const cs::CSQueryFriendListRes& oRes );
    // 处理好友请求回复的结果
    void handle_friend_reply( const cs::CSAddFriendResultNotify& oRes);
    // 处理删除好友结果
    void handle_del_friend_result( const cs::CSDelFriendRes& oRes );
    // 处理好友列表变动
    void handle_friend_update_notify( const cs::CSUpdateFriendListNotify& oRes );
    // 修改用户信息结果
    void handle_modify_user_result( const cs::CSModifyUserInfoRes& oRes );
};

#endif // FRIENDMESSAGEMGR_H
