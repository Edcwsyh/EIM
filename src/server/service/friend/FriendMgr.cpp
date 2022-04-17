/*
    > File Name: FriendMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月08日 星期五 19时11分26秒
*/

#include "FriendMgr.hpp"
#include "base/Singleton.hpp"
#include "base_user.pb.h"
#include "base_user_message.pb.h"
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
    oActuator.register_message( cs::CS_DEL_FRIEND_REQ, std::make_unique<cs::CSDelFriendReq>() );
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
        //用户在同一进程的情况
        //添加用户验证信息
        pUser->add_friend_verify_info( oUser.get_userid() );
        cs::CSAddFriendNodify oNotify;
        oNotify.set_verifyinfo( oReq.verifyinfo() );
        oMsgMgr.send_notify( pUser->get_socketid(), cs::CS_ADD_FRIEND_NODIFY, oNotify );
    } else {
        baseproto::UserMessage oMsg;
        oMsg.set_target( oReq.userid() );
        oMsg.set_source( oUser.get_userid() );
        oMsg.set_messagetype( baseproto::UserMessage::USER_MSG_ADD_FRIEND_REQ );
        // TODO MessageID
        oMsgMgr.send_request( GlobalConnect::instance().get_socket_id(), 0, 0, oMsg );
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
        if ( oReq.result() ) {
            //用户同意添加好友
            oUser.add_friend( pUser->get_userid() );
            pUser->add_friend( oUser.get_userid() );
            // 下发通知pUser添加好友成功通知
            cs::CSAddFriendResultNotify oNotify;
            baseproto::UserInfo* pUserInfo = oNotify.mutable_userinfo();
            if ( !pUserInfo ) {
                throw EdcLogException( -1, "protobuf exception" );
            }
            pUserInfo->set_userid( oUser.get_userid() );
            pUserInfo->set_account( oUser.get_account() );
            oNotify.set_result( oReq.result() );
            oMsgMgr.send_notify( pUser->get_userid(), cs::CS_ADD_FRIEND_NODIFY, oNotify );

            // 填充oRes的数据
            pUserInfo = oNotify.release_userinfo();
            if ( !pUserInfo ) {
                throw EdcLogException( -1, "protobuf exception" );
            }
            pUserInfo->set_userid( pUser->get_userid() );
            pUserInfo->set_account( pUser->get_account() );
            oRes.set_allocated_userinfo( pUserInfo );
        } else {
            //用户拒绝添加好友
            cs::CSAddFriendResultNotify oNotify;
            oNotify.set_result( oReq.result() );
            oMsgMgr.send_notify( pUser->get_userid(), cs::CS_ADD_FRIEND_NODIFY, oNotify );
        }
    } else {
        // 用户不在本进程的情况
        baseproto::UserMessage oMessage;
        oMessage.set_target( oReq.userid() );
        oMessage.set_source( oUser.get_userid() );
        uint32_t uResult = oReq.result();
        oMessage.set_content( (const char*)&uResult, sizeof( uint32_t ) );;
        oMessage.set_messagetype( baseproto::UserMessage::USER_MSG_DEL_FRIEND );
        
        //TODO 新增消息处理协议
        oMsgMgr.send_request( GlobalConnect::instance().get_socket_id(), 0, 0, oMessage );
    }
    return 0;
}

// 删除好友请求
void FriendMgr::hanle_del_friend_req( User& oUser, uint64_t uSeqID, const cs::CSDelFriendReq& oReq ) 
{
    cs::CSDelFriendRes oRes;
    int iRet = 0;
    exception_hanle(
        iRet, 
        proc_del_friend( oUser, oReq, oRes )
    );
    oRes.set_error( iRet );
    oMsgMgr.send_message( oUser.get_socketid(), cs::CS_DEL_FRIEND_RES, uSeqID, oRes );
}

// 删除好友请求
int FriendMgr::proc_del_friend( User& oUser, const cs::CSDelFriendReq& oReq, cs::CSDelFriendRes& oRes )
{
    if ( !oUser.is_friend( oReq.userid() ) ) {
        LOG_ERR( "%s | The user is not a friend, user id : %lu", oReq.userid() );
        // 返回0, 存在一种情况, 两名用户同时删除对方好友, 那么后一名用户就会执行到这
        return 0;
    }
    User* pUser = UserMgr::instance().get_user_by_id( oReq.userid() );
    if ( pUser ) {
        // 用户在同一进程的情况
        oUser.delete_friend( oReq.userid() );
        pUser->delete_friend( oUser.get_userid() );
        // 通知用户好友被删除
        cs::CSUpdateFriendListNotify oNotify;
        oNotify.set_operatetyep( cs::CSUpdateFriendListNotify::FRIEND_LIST_DELETE );
        auto* pPBUser = oNotify.add_userlist();
        if ( !pPBUser ) {
            LOG_ERR( "Protobuf exeption" );
            return -1;
        }
        pPBUser->set_userid( oUser.get_userid() );
        oMsgMgr.send_notify( pUser->get_socketid(), cs::CS_UPDATE_FRIEND_LIST_NOTIFY, oNotify );
    } else {
        // 用户不在线或不在本进程
        baseproto::UserMessage oMessage;
        oMessage.set_target( oReq.userid() );
        oMessage.set_source( oUser.get_userid() );
        oMessage.set_messagetype( baseproto::UserMessage::USER_MSG_DEL_FRIEND );
        //TODO 新增消息处理协议
        oMsgMgr.send_request( GlobalConnect::instance().get_socket_id(), 0, 0, oMessage );
    }
    return 0;
}

}
