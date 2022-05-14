/*
    > File Name: LoginMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月26日 星期三 14时38分33秒
*/

#include "BaseMsgMgr.hpp"
#include "BaseServer.hpp"
#include "LoginActuator.hpp"
#include "LoginMgr.hpp"
#include "base/Singleton.hpp"
#include "base_user.pb.h"
#include "cs_enum.pb.h"
#include "cs_friend.pb.h"
#include "exception/EdcBaseException.hpp"
#include "exception/LogException.hpp"
#include "framework/GlobalServer.hpp"
#include "database/GlobalDBMgr.hpp"
#include "ss_database.pb.h"
#include "ss_enum.pb.h"
#include "cs_login.pb.h"
#include "ss_login.pb.h"
#include "log/LogMgr.hpp"
#include "user/GlobalUser.hpp"
#include "user/GlobalUserMgr.hpp"
#include "framework/GlobalMsgMgr.hpp"
#include "framework/GlobalServerMgr.hpp"
#include <exception>
#include <functional>
#include <google/protobuf/message.h>
#include <memory>
#include <utility>
#include "ExceptionTools.h"
#include "framework/GlobalDispener.hpp"
#include "tools/cryptopp/EncryptMgr.hpp"

namespace EIM {

void LoginMgr::init() {
    LoginActuator& oActuator = LoginActuator::instance();
    // 注册协议
    oActuator.register_message( cs::CS_REGISTER_REQ, std::make_unique<cs::CSRegisterReq>() );
    oActuator.register_message( cs::CS_LOGIN_REQ, std::make_unique<cs::CSLoginReq>() );
    oActuator.register_message( cs::CS_QUERY_FRIEND_LIST_REQ, std::make_unique<cs::CSQueryFriendListReq>() );
    oActuator.register_message( ss::SS_LOGIN_RES, std::make_unique<ss::SSLoginRes>() );
    oActuator.register_message( ss::SS_LOGOUT_REQ, std::make_unique<ss::SSLogoutReq>() );
    oActuator.register_message( ss::SS_LOGOUT_RES, std::make_unique<ss::SSLogoutRes>() );
}

//注册请求
void LoginMgr::handle_register_req( uint64_t uSeqID, uint64_t ullSocketID, const cs::CSRegisterReq& stReq ) 
{
    int iRet = proc_register( stReq, ullSocketID, uSeqID );
    //若发生错误, 则填充并回包
    if ( iRet ) {
        cs::CSRegisterRes stRes;
        stRes.set_error( iRet );
        GlobalMsgMgr::instance().send_message( ullSocketID, cs::CS_REGISTER_RES, uSeqID, stRes ); //发送数据
    }
}

//登录请求
void LoginMgr::handle_login_req( uint64_t uSeqID, uint64_t ullSocketID, const cs::CSLoginReq& stReq) {
    cs::CSLoginRes stRes;
    int iRet = 0;
    exception_hanle(
        iRet, 
        proc_login( stReq, stRes, ullSocketID, uSeqID )
    );
    //发生错误回包
    if ( iRet ) {
        stRes.set_error( iRet );
        GlobalMsgMgr::instance().send_message( ullSocketID, cs::CS_LOGIN_RES, uSeqID, stRes ); //发送数据
    }
}

//登出请求
void LoginMgr::handle_logout_req( uint64_t uSeqID, uint64_t ullSocketID, const ss::SSLogoutReq& oReq ) {
    //通过SocketID找到对应用户
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_id( oReq.userid() );
    int iRet = 0;
    ss::SSLogoutRes stRes;
    if ( pUser ) {
        exception_hanle(
            iRet, 
            proc_logout( *pUser, oReq, stRes, uSeqID )
        );
    } else {
        iRet = ERR_EXIST_USER;
        LOG_ERR( "User does not exist!, user id : %llu", oReq.userid() );
    }
    stRes.set_error( iRet );
    GlobalMsgMgr::instance().send_message( ullSocketID, ss::SS_LOGOUT_RES, uSeqID, stRes ); //发送数据
}

//处理注册请求
int LoginMgr::proc_register( const cs::CSRegisterReq& oCSReq, uint64_t ullSocketID, uint64_t uSeqID ) {
    auto& oUserInfo = oCSReq.userinfo();
    //先查找是否存在相同的用户
    GlobalUser* pUser = 
        GlobalUserMgr::instance().get_user_by_account( oUserInfo.account() );
    if ( pUser ) {
        LOG_ERR( "Register fail, account already exist, account : %s", 
                oUserInfo.account().c_str() );
        return ERR_EXIST_USER;
    }
    //请求数据库注册新的用户
    GlobalDBMgr::instance().create_user( ullSocketID, uSeqID, oUserInfo );
    return 0;
}

//处理登录请求实体
int LoginMgr::proc_login( const cs::CSLoginReq& oCSReq, cs::CSLoginRes& oCSRes, uint64_t ullSocketID, uint64_t uSeqID ) {
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_account( oCSReq.account() );
    if ( !pUser ) {
        LOG_ERR( "The user does not exist, user account : %s", oCSReq.account().c_str() );
        return ERR_NO_USER;
    }
    //校验密码
    std::string oInPwd = Edc::EncryptMgr::instance().md5_encrypt( oCSReq.password() );
    if ( pUser->get_password() != oInPwd ) {
        LOG_ERR( "User password error, user password : %s, input password : %s", 
                pUser->get_password().c_str(), oInPwd.c_str() );
        return ERR_PASSWORD_ERROR;
    }
    //判断用户是否在线，若在线，则踢下线
    if ( pUser->is_online() ) {
        // 存在与Global的连接时直接断开旧连接
        if ( pUser->get_socket_id() ) {
            GlobalDispener::instance().disconnect_socketid( pUser->get_socket_id() );
        }
        GlobalUserMgr::instance().update_socket_id( *pUser, ullSocketID );
        int iRet = user_logout( uSeqID, *pUser, ullSocketID );
        if ( iRet ) {
            LOG_ERR( "%s | User offline failure, error code : %d", pUser->debug_info().c_str(), iRet );
            return iRet;
        }
    } else {
        //若用户未在线，直接请求登录
        GlobalUserMgr::instance().update_socket_id( *pUser, ullSocketID );
        user_login_to_service( *pUser, uSeqID, ullSocketID >> 32 );
    }
    return 0;
}


//处理登出请求实体 预留该函数，方便后续扩展
int LoginMgr::proc_logout( GlobalUser& oUser, const ss::SSLogoutReq& oCSReq, ss::SSLogoutRes& oCSRes, uint64_t uSeqID ) {
    auto pServer = GlobalServerMgr::instance().get_server_by_id( oUser.get_server_id() );
    if ( !pServer ) {
        LOG_ERR( "Server not found, server id : %lu", oUser.get_server_id() );
        return -1;
    }
    GlobalServerMgr::instance().event_user_logout( *pServer );
    oUser.set_server_id( 0 );
    return 0;
}

int LoginMgr::user_login_to_service( GlobalUser& oUser, uint64_t uSeqID, uint32_t uLoginIp ) const noexcept
{
    ss::SSLoginReq ssReq;
    ssReq.set_userid( oUser.get_userid() );
    ssReq.set_ipaddress( uLoginIp );
    GlobalServer& oService = GlobalServerMgr::instance().get_server(); //得到一个服务器对象的原始迭代器
    oUser.set_server_id( oService.get_server_id() ); //记录用户所在的服务器ID
    LOG_INFO( "User start login to server : { %s }", oUser.debug_info().c_str() );
    // 发送登录请求到Service
    GlobalMsgMgr::instance().send_request( oUser.get_socket_id(), oService.get_socket_id(), ss::SS_LOGIN_REQ, uSeqID, ssReq );
    return 0;
}

int LoginMgr::user_logout( uint64_t uSeqID, GlobalUser& oUser, uint64_t ullSocketID ) {
    if ( !oUser.get_server_id() ) {
        LOG_ERR( "%s | User not logged in!" );
        return ERR_USER_NOT_LOGIN;
    }
    // 请求Service进程退出登录
    ss::SSLogoutReq ssReq;
    ssReq.set_userid( oUser.get_userid() );
    ssReq.set_socketid( ullSocketID );
    GlobalServer* pService = GlobalServerMgr::instance().get_server_by_id( oUser.get_server_id() );
    GlobalMsgMgr::instance().send_request( ullSocketID, pService->get_socket_id(), ss::SS_LOGOUT_REQ, uSeqID, ssReq );
    return 0;
}

void LoginMgr::handle_login_res( uint64_t uSeqID, ss::SSLoginRes& stReq ) const noexcept {
    cs::CSLoginRes oRes;
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_id( stReq.userid() );
    if ( !pUser ) {
        LOG_ERR( "User does not exist, user id : %lu, seq id : %lu", stReq.userid(), uSeqID );
        return ;
    }
    int iRet = 0;
    exception_hanle(
        iRet, 
        proc_login_res( *pUser, stReq, oRes )
    );
    oRes.set_error( iRet );
    GlobalMsgMgr::instance().send_message( pUser->get_socket_id(), cs::CS_LOGIN_RES, uSeqID, oRes );
}

int LoginMgr::proc_login_res( const GlobalUser& oUser, const ss::SSLoginRes& stReq, 
        cs::CSLoginRes& stRes ) const 
{
    stRes.set_error( 0 );
    auto pServer = GlobalServerMgr::instance().get_server_by_id( oUser.get_server_id() );
    if ( !pServer ) {
        LOG_ERR( "Server not found, server id : %lu", oUser.get_server_id() );
        return -1;
    }
    stRes.set_port( pServer->get_service_port() );
    stRes.set_address( pServer->get_bin_ip() );
    stRes.set_verifykey( stReq.verifykey() );
    stRes.set_userid( oUser.get_userid() );
    GlobalServerMgr::instance().event_user_login( *pServer ); //触发用户登录事件
    return 0;
}

void LoginMgr::proc_register_res( uint64_t ullClientSocketID, uint64_t uSeqID, const ss::SSAddUserRes& oRes ) {
    cs::CSRegisterRes oCSRes;
    oCSRes.set_error( oRes.error() );
    auto pUser = std::make_unique<GlobalUser>();
    if ( !pUser ) {
        LOG_ERR( "Failed to allocate user object" );
        oCSRes.set_error( -1 );
    } else {
        // 新建用户对象, 添加到GlobalUserMgr
        pUser->from_protocol_user( oRes.userinfo() );
        LOG_INFO ( "New user : %s", pUser->debug_info().c_str() );
        GlobalUserMgr::instance().insert_user( std::move( pUser ) );
    }
    GlobalMsgMgr::instance().send_message( ullClientSocketID, cs::CS_REGISTER_RES, uSeqID, oCSRes );
}

//处理登出结果( 请求至Service )
void LoginMgr::handle_logout_res( uint64_t uSeqID, uint64_t ullSocketID, const ss::SSLogoutRes& oReq) {
    int iRet = 0;
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_id( oReq.userid() );
    if ( !pUser ) {
        LOG_ERR( "User not found, user id : %lu", oReq.userid() );
        iRet = -1;
    } else {
        exception_hanle(
            iRet, 
            user_login_to_service( *pUser, uSeqID, ullSocketID >> 32 )
        );
    }
    if ( iRet ) {
        cs::CSLoginRes oRes;
        oRes.set_error( iRet );
        GlobalMsgMgr::instance().send_message( oReq.socketid(), cs::CS_LOGIN_RES, uSeqID, oRes );
    }
}

//处理查询好友列表请求
void LoginMgr::hanle_query_friend_req( uint64_t ullSocketID, uint64_t uSeqID, const cs::CSQueryFriendListReq& oReq ) 
{
    cs::CSQueryFriendListRes oRes;
    int iRet = 0;
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_socketid( ullSocketID );
    if ( !pUser ) {
        iRet = -1;
    } else {
        exception_hanle(
            iRet, 
            proc_query_friend_req( *pUser, oReq, oRes )
        );
    }
    oRes.set_error( iRet );
    GlobalMsgMgr::instance().send_message( ullSocketID, cs::CS_QUERY_FRIEND_LIST_RES, uSeqID, oRes );
}

int LoginMgr::proc_query_friend_req( GlobalUser& oUser, const cs::CSQueryFriendListReq& oReq, cs::CSQueryFriendListRes& oRes )
{
    for ( auto ullUserID : oReq.useridlist() ) {
        GlobalUser* pFriend = GlobalUserMgr::instance().get_user_by_id( ullUserID );
        if ( !pFriend ) {
            LOG_ERR( "%s | User not found, user id : %lu", oUser.debug_info().c_str(), ullUserID );
            continue;
        }
        auto pPBFriend = oRes.add_userlist();
        if ( !pPBFriend ) {
            LOG_ERR( "Protobuf exception" );
            continue;
        }
        pFriend->to_base_protocol( *pPBFriend );
    }
    return 0;
}

}
