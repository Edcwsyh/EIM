/*
    > File Name: FriendMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月08日 星期五 15时02分54秒
*/

#ifndef __FRIENDMGR_EDC__
#define __FRIENDMGR_EDC__

#include "base/Singleton.hpp"
#include "cs_friend.pb.h"
#include <cstdint>

namespace ss {
    typedef cs::CSQueryUserNameReq SSQueryUserNameReq;
    typedef cs::CSQueryUserNameRes SSQueryUserNameRes;
}

namespace Service {

class User;

class FriendMgr : public Edc::Singleton<FriendMgr> {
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
    FriendMgr() = default;
    explicit FriendMgr( const FriendMgr& ) = delete;
    explicit FriendMgr( FriendMgr&& ) = delete;
    ~FriendMgr() = default;
    FriendMgr& operator=( const FriendMgr& ) = delete;
    FriendMgr& operator=( FriendMgr&& ) = delete;

    void init();

    // 处理添加好友请求
    void handle_add_friend( User& oUser, uint32_t uSeqID, const cs::CSAddFriendReq& oReq );
    // 添加好友实体处理请求
    int proc_add_friend( User& oUser, const cs::CSAddFriendReq& oReq, cs::CSAddFriendRes& oRes );
    // 处理查找用户
    void handle_search_user( User& oUser, uint32_t uReqID, const cs::CSQueryUserNameReq& oReq );
    // 查找用户结果
    void hanle_search_user_res( User& oUser, uint32_t uSeqID, const ss::SSQueryUserNameRes& oRes );
    // 查找用户实体结果
    int proc_search_user_res( User& oUser, const ss::SSQueryUserNameRes& oRes );
    // 处理回复添加好友请求
    void handle_respon_add_friend( User& oUser, uint32_t uSeqID, const cs::CSResponAddReq& oReq );
    // 回复添加好友实体
    int proc_respon_add_friend( User& oUser, const cs::CSResponAddReq& oReq, cs::CSResponAddRes& oRes);
    // 删除好友请求
    void hanle_del_friend_req( User& oUser, uint64_t uSeqID, const cs::CSDelFriendReq& oReq );
    // 删除好友请求
    int proc_del_friend( User& oUser, const cs::CSDelFriendReq& oReq, cs::CSDelFriendRes& oRes );

//Static Member Function
public:
    
};

}

#endif
