/*
    > File Name: FriendMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月08日 星期五 15时02分54秒
*/

#ifndef __FRIENDMGR_EDC__
#define __FRIENDMGR_EDC__

#include "base/Singleton.hpp"
#include "base_user.pb.h"
#include "cs_friend.pb.h"
#include "ss_server.pb.h"
#include "ServiceeErrorCode.h"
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
    enum ErrorCode {
        // 好友请求已经存在
        ERROR_FRIEND_REQUEST_ALREALY_EXIST = ServiceError::ENM_SERVICE_FRIEND_BEGIN, 
        ERR_ALREALY_FRIEND,  //已经是好友了 220001
        ERR_PASSWORD,  //密码错误 220002
    };
    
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
    /**
     * @description notify_firend_add 通知好友申请
     *
     * @param oUser 本用户
     * @param oPBUser 申请用户的基本信息
     * @param verifyInfo 验证消息
     *
     * @return 
     */
    int notify_friend_add( User& oUser, baseproto::UserInfo& oPBUser, const std::string& verifyInfo );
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
    // 通知添加好友结构
    int notify_add_friend_res( User& oUser, baseproto::UserInfo* oPBUser, bool bResult );
    // 删除好友请求
    void hanle_del_friend_req( User& oUser, uint64_t uSeqID, const cs::CSDelFriendReq& oReq );
    // 删除好友请求
    int proc_del_friend( User& oUser, const cs::CSDelFriendReq& oReq, cs::CSDelFriendRes& oRes );
    // 通知好友删除
    int notify_friend_del( User& oUser, uint64_t ullUserID );
    // 处理用户修改个人信息
    void handle_modify_userinfo( User& oUser, uint64_t uSeqID, const cs::CSModifyUserInfoReq& oReq );
    int proc_modify_userinfo( User& oUser, uint64_t uSeqID,  const cs::CSModifyUserInfoReq& oReq, cs::CSModifyUserInfoRes& oRes );
    // 处理同步用户数据至Global的结果
    void hanle_sync_user_data_result( User& oUser, uint64_t uSeqID, const ss::SSSycnUserDataRes& oRes );

//Static Member Function
public:
    
};

}

#endif
