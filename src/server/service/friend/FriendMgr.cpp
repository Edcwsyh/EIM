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
#include "ss_server.pb.h"
#include "MessageMgr.hpp"
#include "tools/cryptopp/EncryptMgr.hpp"

namespace Service {

void FriendMgr::init() {
    auto& oActuator = FriendActuator::instance();
    oActuator.register_message( cs::CS_ADD_FRIREND_REQ, std::make_unique<cs::CSAddFriendReq>() );
    oActuator.register_message( cs::CS_QUERY_USER_NAME_REQ, std::make_unique<cs::CSQueryUserNameReq>() );
    oActuator.register_message( cs::CS_RESPOND_ADD_REQ, std::make_unique<cs::CSResponAddReq>() );
    oActuator.register_message( ss::SS_QUERY_USER_NAME_RES, std::make_unique<ss::SSQueryUserNameRes>() );
    oActuator.register_message( cs::CS_DEL_FRIEND_REQ, std::make_unique<cs::CSDelFriendReq>() );
    oActuator.register_message( cs::CS_MODIFY_USER_INFO_REQ, std::make_unique<cs::CSModifyUserInfoReq>() );
    oActuator.register_message( ss::SS_SYNC_USER_DATA_RES, std::make_unique<ss::SSSycnUserDataRes>() );
}

void FriendMgr::handle_add_friend( User& oUser, uint32_t uSeqID, const cs::CSAddFriendReq& oReq ) {
    cs::CSAddFriendRes oRes;
    int iRetCode = 0;
    exception_hanle(
        iRetCode, 
        proc_add_friend( oUser, oReq, oRes )
    );
    oRes.set_error( iRetCode );
    oMsgMgr.send_message( oUser.get_socketid(), cs::CS_ADD_FRIREND_RES, uSeqID, oRes );
}


int FriendMgr::proc_add_friend( User& oUser, const cs::CSAddFriendReq& oReq, cs::CSAddFriendRes& oRes ) {
    //先判断是否已经是好友
    if ( oUser.is_friend( oReq.userid() ) ) {
        LOG_ERR( "%s | Failed to add a friend because the user is already a friend, userid : %lu", 
            oUser.debug_info().c_str(), oReq.userid() );
        return ERR_ALREALY_FRIEND;
    }
    // 先转化基本信息
    baseproto::UserInfo oPBUser;
    oUser.to_base_protobuf( oPBUser );
    User* pUser = UserMgr::instance().get_user_by_id( oReq.userid() );
    // 构造一个好友请求消息
    baseproto::UserMessage oMsg;
    oMsg.set_target( oReq.userid() );
    oMsg.set_source( oUser.get_userid() );
    oMsg.set_messagetype( baseproto::UserMessage::USER_MSG_ADD_FRIEND_REQ );
    oMsg.set_content( oReq.verifyinfo() );
    oMsg.set_extradata( oPBUser.SerializeAsString() ); //将用户数据存放到消息包的额外数据中
    if ( pUser ) {
        //用户在同一进程的情况, 直接调用消息模块进行处理
        MessageMgr::instance().handle_user_message( *pUser, oMsg );
    } else {
        // 用户不在线或离线, 转给Global处理
        oMsgMgr.send_request( oUser.get_socketid(), GlobalConnect::instance().get_socket_id(), ss::SS_FORWARD_REQ, 0, oMsg );
    }
    return 0;
}

// 通知好友申请
int FriendMgr::notify_friend_add( User& oUser, baseproto::UserInfo& oPBUser, const std::string& verifyInfo ) {
    cs::CSAddFriendNodify oNotify;
    // 给出基本的用户消息
    oNotify.set_allocated_userinfo( &oPBUser ); //直接引用参数
    oNotify.set_verifyinfo( verifyInfo );
    oMsgMgr.send_notify( oUser.get_socketid(), cs::CS_ADD_FRIEND_NODIFY, oNotify );
    oNotify.release_userinfo(); //使用完记得release
    return 0;
}

// 处理查找用户
void FriendMgr::handle_search_user( User& oUser, uint32_t uReqID, const cs::CSQueryUserNameReq& oReq ) {
    oMsgMgr.send_request( oUser.get_socketid(), GlobalConnect::instance().get_socket_id(), ss::SS_QUERY_USER_NAME_REQ, uReqID, oReq );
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
    // 先验证是否已经是好友
    if ( oUser.is_friend( oReq.userid() ) ) {
        LOG_ERR( "%s | They're already friends!, user id : %lu", oUser.debug_info().c_str(), oReq.userid() );
        return ERR_ALREALY_FRIEND;
    }
    // 验证请求
    if ( !oUser.verify_friend_request( oReq.msgidx(), oReq.userid() ) ) {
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
            baseproto::UserInfo oPBUser;
            oUser.to_base_protobuf( oPBUser );
            notify_add_friend_res( *pUser, &oPBUser, oReq.result() );
        } else {
            //用户拒绝添加好友
            notify_add_friend_res( *pUser, nullptr, oReq.result() );
        }
    } else {
        // 用户不在本进程的情况
        baseproto::UserMessage oMessage;
        oMessage.set_target( oReq.userid() );
        oMessage.set_source( oUser.get_userid() );
        oMessage.set_messagetype( baseproto::UserMessage::USER_MSG_ADD_FRIEND_RES );
        // 同意的话则发送用户数据
        if ( oReq.result() ) {
            baseproto::UserInfo oPBUser;
            oUser.add_friend( oReq.userid() );
            LOG_INFO( "%s | add friend : %lu", oUser.debug_info().c_str(), oReq.userid() );
            oUser.to_base_protobuf( oPBUser );
            LOG_INFO( "%s | to extradata : %s", oUser.debug_info().c_str(), oPBUser.ShortDebugString().c_str() );
            oMessage.set_extradata( oPBUser.SerializeAsString() );
        }
        
        oMsgMgr.send_request( oUser.get_socketid(), GlobalConnect::instance().get_socket_id(), ss::SS_FORWARD_REQ, 0, oMessage );
    }
    return 0;
}

// 通知添加好友结果
int FriendMgr::notify_add_friend_res( User& oUser, baseproto::UserInfo* pPBUser, bool bResult ) {
    // 下发通知pUser添加好友成功通知
    cs::CSAddFriendResultNotify oNotify;
    if ( pPBUser ) {
        oNotify.set_allocated_userinfo( pPBUser );
    }
    oNotify.set_result( bResult );
    oMsgMgr.send_notify( oUser.get_socketid(), cs::CS_ADD_FRIEND_RESULT_NOTIFY, oNotify );
    if ( oNotify.has_userinfo() ) {
        oNotify.release_userinfo(); //使用完记得release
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
        LOG_ERR( "%s | The user is not a friend, user id : %lu", oUser.debug_info().c_str(), oReq.userid() );
        // 返回0, 存在一种情况, 两名用户同时删除对方好友, 那么后一名用户就会执行到这
        return 0;
    }
    User* pUser = UserMgr::instance().get_user_by_id( oReq.userid() );
    oUser.delete_friend( oReq.userid() );
    // 构造一个用户删除消息
    baseproto::UserMessage oMessage;
    oMessage.set_target( oReq.userid() );
    oMessage.set_source( oUser.get_userid() );
    oMessage.set_messagetype( baseproto::UserMessage::USER_MSG_DEL_FRIEND );
    if ( pUser ) {
        // 用户在同一进程的情况, 调用消息模块进行处理
        MessageMgr::instance().handle_user_message( *pUser, oMessage );
    } else {
        // 用户不在线或不在本进程, 转发到Global
        oMsgMgr.send_request( oUser.get_socketid(),  GlobalConnect::instance().get_socket_id(), ss::SS_FORWARD_REQ, 0, oMessage );
    }
    return 0;
}

// 通知好友删除
int FriendMgr::notify_friend_del( User& oUser, uint64_t ullUserID ) {
    cs::CSUpdateFriendListNotify oNotify;
    oNotify.set_operatetyep( cs::CSUpdateFriendListNotify::FRIEND_LIST_DELETE );
    auto* pPBUser = oNotify.add_userlist();
    if ( !pPBUser ) {
        LOG_ERR( "Protobuf exeption" );
        return -1;
    }
    pPBUser->set_userid( ullUserID );
    LOG_INFO( "Notify : { %s }", oNotify.ShortDebugString().c_str() );
    oMsgMgr.send_notify( oUser.get_socketid(), cs::CS_UPDATE_FRIEND_LIST_NOTIFY, oNotify );
    return 0;
}

// 处理用户修改个人信息
void FriendMgr::handle_modify_userinfo( User& oUser, uint64_t uSeqID, const cs::CSModifyUserInfoReq& oReq ) 
{
    cs::CSModifyUserInfoRes oRes;
    int iRetCode = 0;
    exception_hanle(
        iRetCode, 
        proc_modify_userinfo( oUser, uSeqID, oReq, oRes )
    );
    if ( iRetCode ) {
        oRes.set_error( iRetCode );
        oMsgMgr.send_message( oUser.get_socketid(), cs::CS_MODIFY_USER_INFO_RES, uSeqID, oRes );
    }
}

int FriendMgr::proc_modify_userinfo( User& oUser,uint64_t uSeqID, const cs::CSModifyUserInfoReq& oReq, cs::CSModifyUserInfoRes& oRes )
{
    // TODO 进行信息修改
    // 要先验证密码
    if ( oReq.modifytype() & cs::CSModifyUserInfoReq::MODIFY_USER_PASSWORD ) {
        std::string oOldPwd = Edc::EncryptMgr::instance().md5_encrypt( oReq.oldpassword() );
        if ( oOldPwd != oUser.get_password() ) {
            LOG_ERR( "User password error, user input : %s, correct : %s", 
                oOldPwd.c_str(), oUser.get_password().c_str() );
            return ERR_PASSWORD;
        }
        oUser.set_password( Edc::EncryptMgr::instance().md5_encrypt( oReq.userinfo().passowrd() ) );
    }
    if ( oReq.modifytype() & cs::CSModifyUserInfoReq::MODIFY_USER_NAME ) {
        oUser.set_name( oReq.userinfo().username() );
    }
    if ( oReq.modifytype() & cs::CSModifyUserInfoReq::MODIFY_USER_GENDER ) {
        oUser.set_gender( oReq.userinfo().gender() );
    }
    if ( oReq.modifytype() & cs::CSModifyUserInfoReq::MODIFY_USER_BIRTHDAY ) {
        oUser.set_birthday( oReq.userinfo().birthday() );
    }
    // 同步数据到Global
    ss::SSSycnUserDataReq oSSReq;
    auto pUser = oSSReq.mutable_userinfo();
    if ( !pUser ) {
        LOG_ERR( "Protobuf exception" );
        return -1;
    }
    oUser.to_base_protobuf( *pUser );
    pUser->set_passowrd( oUser.get_password() );
    oMsgMgr.send_request( oUser.get_socketid(), GlobalConnect::instance().get_socket_id(), ss::SS_SYNC_USER_DATA_REQ, uSeqID, oSSReq );
    return 0;
}

    // 处理同步用户数据至Global的结果
void FriendMgr::hanle_sync_user_data_result( User& oUser, uint64_t uSeqID, const ss::SSSycnUserDataRes& oRes )
{
    cs::CSModifyUserInfoRes oCSRes;
    oCSRes.set_error( oRes.error() );
    oMsgMgr.send_message( oUser.get_socketid(), cs::CS_MODIFY_USER_INFO_RES, uSeqID, oCSRes );
}

}
