/*
    > File Name: FriendMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月08日 星期五 19时11分26秒
*/

#include "FriendMgr.hpp"
#include "base/Singleton.hpp"
#include "cs_friend.pb.h"
#include "exception/EdcBaseException.hpp"
#include "log/LogMgr.hpp"
#include "ServiceMsgMgr.h"
#include "cs_enum.pb.h"
#include "ss_enum.pb.h"
#include "User.hpp"
#include "UserMgr.hpp"
#include "GlobalConnect.hpp"
#include <exception>
#include "ExceptionTools.h"

namespace Service {

void FriendMgr::handle_add_friend( User& oUser, uint32_t uSeqID, const cs::CSAddFriendReq& oReq ) {
    cs::CSAddFriendRes oRes;
    exception_hanle(
        oRes.set_error( proc_add_friend( oUser, oReq, oRes ) );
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
void hanle_search_user_res( User& oUser, uint32_t uSeqID, const ss::SSQueryUserNameRes& oRes ) {
    if ( oRes.error() ) {
        LOG_ERR( "An error occurred in finding the user, error code : %d", oRes.error() );
    }
    oMsgMgr.send_message( oUser.get_socketid(), cs::CS_QUERY_USER_NAME_RES, uSeqID, oRes );
}

}
