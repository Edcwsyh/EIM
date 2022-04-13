/*
    > File Name: FriendMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月08日 星期五 19时11分26秒
*/

#include "FriendMgr.hpp"
#include "base/Singleton.hpp"
#include "base_user.pb.h"
#include "cs_friend.pb.h"
#include "exception/EdcBaseException.hpp"
#include "exception/LogException.hpp"
#include "log/LogMgr.hpp"
#include "ServiceMsgMgr.h"
#include "cs_enum.pb.h"
#include "ss_enum.pb.h"
#include "User.hpp"
#include "UserMgr.hpp"
#include "GlobalConnect.hpp"
#include <exception>
#include <memory>
#include "ExceptionTools.h"
#include "FriendActuator.hpp"

namespace Service {

void FriendMgr::init() {
    auto& oActuator = FriendActuator::instance();
    oActuator.register_message( cs::CS_ADD_FRIREND_REQ, std::make_unique<cs::CSAddFriendReq>() );
    oActuator.register_message( cs::CS_QUERY_USER_NAME_REQ, std::make_unique<cs::CSQueryUserNameReq>() );
    oActuator.register_message( cs::CS_RESPOND_ADD_REQ, std::make_unique<cs::CSResponAddReq>() );
    oActuator.register_message( ss::SS_QUERY_USER_NAME_RES, std::make_unique<ss::SSQueryUserNameRes>() );
}

void FriendMgr::handle_add_friend( User& oUser, uint32_t uSeqID, const cs::CSAddFriendReq& oReq ) {
    cs::CSAddFriendRes oRes;
    int iRetCode = 0;
    exception_hanle(
        iRetCode, 
        proc_add_friend( oUser, oReq, oRes )
    );
    oMsgMgr.send_message( oUser.get_socketid(), cs::CS_ADD_FRIREND_RES, uSeqID, oRes );
}


int FriendMgr::proc_add_friend( User& oUser, const cs::CSAddFriendReq& oReq, cs::CSAddFriendRes& oRes ) {
    //先判断是否已经是好友
    if ( oUser.is_friend( oReq.userid() ) ) {
        LOG_ERR( "%s | Failed to add a friend because the user is already a friend, userid : %lu", 
            oUser.debug_info().c_str(), oReq.userid() );
    }
    User* pUser = UserMgr::instance().get_user_by_id( oReq.userid() );
    if ( pUser ) {
        //添加用户验证信息
        pUser->add_friend_verify_info( oUser.get_userid() );
        //用户在同一进程的情况
        cs::CSAddFriendNodify oNotify;
        oNotify.set_verifyinfo( oReq.verifyinfo() );
        oMsgMgr.send_notify( pUser->get_socketid(), cs::CS_ADD_FRIEND_NODIFY, oNotify );
    } else {
        // TODO 用户不在线或不在同一进程的情况
    }
    return 0;
}

// 处理查找用户
void FriendMgr::handle_search_user( User& oUser, uint32_t uReqID, const cs::CSQueryUserNameReq& oReq ) {
    oMsgMgr.send_request( GlobalConnect::instance().get_socket_id(), ss::SS_QUERY_USER_NAME_REQ, uReqID, oReq );
}

// 查找用户结果
void FriendMgr::hanle_search_user_res( User& oUser, uint32_t uSeqID, const ss::SSQueryUserNameRes& oRes ) {
    if ( oRes.error() ) {
        LOG_ERR( "An error occurred in finding the user, error code : %d", oRes.error() );
    }
    oMsgMgr.send_message( oUser.get_socketid(), cs::CS_QUERY_USER_NAME_RES, uSeqID, oRes );
}

// 处理回复添加好友请求
void FriendMgr::handle_respon_add_friend( User& oUser, uint32_t uSeqID, const cs::CSResponAddReq& oReq ) {
    cs::CSResponAddRes oRes;
    int iRetCode = 0;
    exception_hanle( 
        iRetCode, 
        proc_respon_add_friend( oUser, oReq, oRes )
    );
}

// 回复添加好友实体
int FriendMgr::proc_respon_add_friend( User& oUser, const cs::CSResponAddReq& oReq, cs::CSResponAddRes& oRes) {
    if ( !oUser.verify_add_friend( oReq.userid() ) ) {
        LOG_ERR( "%s | No such friend authentication information exists!, user id : %lu", 
            oUser.debug_info().c_str(), oReq.userid() );
        return -1;
    }
    User* pUser = UserMgr::instance().get_user_by_id( oReq.userid() );
    if ( pUser ) {
        // 目标用户在本进程
        oUser.add_friend( pUser->get_userid() );
        pUser->add_friend( oUser.get_userid() );
        // 下发通知pUser添加好友成功通知
        cs::CSAddFriendResultNotify oNotify;
        baseproto::UserInfo* pUserInfo = oNotify.mutable_userinfo();
        if ( !pUserInfo ) {
            throw EdcLogException( -1, "protobuf exception" );
        }
        oUser.to_protocol_user( *pUserInfo );
        oMsgMgr.send_notify( pUser->get_userid(), cs::CS_ADD_FRIEND_NODIFY, oNotify );
        // 填充oRes的数据
        oNotify.release_userinfo();
        pUser->to_protocol_user( *pUserInfo );
        oRes.set_allocated_userinfo( pUserInfo );
    } else {
        // TODO 目标用户未在线或不在本进程
    }
    return 0;
}

}
