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
#include "exception/EdcBaseException.hpp"
#include "exception/LogException.hpp"
#include "framework/GlobalServer.hpp"
#include "database/GlobalDBMgr.hpp"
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

namespace EIM {

void LoginMgr::init() {
    LoginActuator& oActuator = LoginActuator::instance();
    //TODO 注册请求函数
    oActuator.register_message( cs::CS_REGISTER_REQ, std::make_unique<cs::CSRegisterReq>() );
    oActuator.register_message( cs::CS_LOGIN_REQ, std::make_unique<cs::CSLoginReq>() );
    oActuator.register_message( cs::CS_LOGOUT_REQ, std::make_unique<cs::CSLogoutReq>() );
}

//注册请求
void LoginMgr::handle_register_req( uint32_t uSeqID, uint64_t ullSocketID, const cs::CSRegisterReq& stReq ) 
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
void LoginMgr::handle_login_req( uint32_t uSeqID, uint64_t ullSocketID, const cs::CSLoginReq& stReq) {
    cs::CSLoginRes stRes;
    int iRet = proc_login( stReq, stRes, ullSocketID, uSeqID );
    //发生错误回包
    if ( iRet ) {
        stRes.set_error( iRet );
        GlobalMsgMgr::instance().send_message( ullSocketID, cs::CS_LOGIN_RES, uSeqID, stRes ); //发送数据
    }
}

//登出请求
void LoginMgr::handle_logout_req( uint32_t uSeqID, uint64_t ullSocketID, const cs::CSLogoutReq& stReq ) {
    //通过SocketID找到对应用户
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_socketid( ullSocketID );
    int iRet = 0;
    cs::CSLogoutRes stRes;
    if ( pUser ) {
        iRet = proc_logout( *pUser, stReq, stRes, uSeqID );
    } else {
        iRet = ERR_EXIST_USER;
        LOG_ERR( "User no login!, Socket id : %llu", ullSocketID );
    }
    //发生错误回包
    if ( iRet ) {
        stRes.set_error( iRet );
        GlobalMsgMgr::instance().send_message( ullSocketID, cs::CS_LOGIN_RES, uSeqID, stRes ); //发送数据
    }
}

//处理注册请求
int LoginMgr::proc_register( const cs::CSRegisterReq& oCSReq, uint64_t ullSocketID, uint32_t uSeqID ) {
    auto oUserInfo = oCSReq.userinfo();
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
int LoginMgr::proc_login( const cs::CSLoginReq& oCSReq, cs::CSLoginRes& oCSRes, uint64_t ullSocketID, uint32_t uSeqID ) {
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_account( oCSReq.account() );
    if ( !pUser ) {
        LOG_ERR( "The user does not exist, user account : %s", oCSReq.account().c_str() );
        return ERR_NO_USER;
    }
    //校验密码
    if ( pUser->get_password() != oCSReq.password() ) {
        LOG_ERR( "User password error, user password : %s, input password : %s", 
                pUser->get_password().c_str(), oCSReq.password().c_str() );
        return ERR_PASSWORD_ERROR;
    }
    //判断用户是否在线，若在线，则踢下线
    if ( pUser->is_online() ) {
        int iRet = user_logout( uSeqID, *pUser, ullSocketID );
        if ( iRet ) {
            LOG_ERR( "%s | User offline failure, error code : %d", pUser->debug_info().c_str(), iRet );
            return iRet;
        }
    } else {
        //若用户未在线，直接请求登录
        //先绑定SocketID
        GlobalUserMgr::instance().update_socket_id( *pUser, ullSocketID );
        user_login_to_service( *pUser, uSeqID );
    }
    return 0;
}


//处理登出请求实体 预留该函数，方便后续扩展
int LoginMgr::proc_logout( GlobalUser& oUser, const cs::CSLogoutReq& oCSReq, cs::CSLogoutRes& oCSRes, uint32_t uSeqID ) {
    return user_logout( uSeqID, oUser );
}

void LoginMgr::user_login_to_service( GlobalUser& oUser, uint64_t uSeqID ) const noexcept{
    ss::SSLoginReq ssReq;
    ssReq.set_userid( oUser.get_userid() );
    GlobalServer& oService = GlobalServerMgr::instance().get_server();
    oUser.set_server_id( oService.get_server_id() ); //记录用户所在的服务器ID
    GlobalMsgMgr::instance().send_request( oService.get_socket_id(), ss::SS_LOGIN_REQ, uSeqID, ssReq );
}

int LoginMgr::user_logout( uint32_t uSeqID, GlobalUser& oUser, uint64_t ullSocketID ) {
    if ( !oUser.get_server_id() ) {
        LOG_ERR( "%s | User not logged in!" );
        return ERR_USER_NOT_LOGIN;
    }
    // 请求Service进程退出登录
    ss::SSLogoutReq ssReq;
    ssReq.set_userid( oUser.get_userid() );
    ssReq.set_socketid( ullSocketID );
    GlobalServer* pService = GlobalServerMgr::instance().get_server_by_id( oUser.get_server_id() );
    GlobalMsgMgr::instance().send_request( pService->get_socket_id(), ss::SS_LOGOUT_REQ, uSeqID, ssReq );
    return 0;
}

void LoginMgr::handle_login_res( uint32_t uSeqID, ss::SSLoginRes& stReq ) const noexcept {
    cs::CSLoginRes oRes;
    auto oUserInfo = stReq.userinfo();
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_id( oUserInfo.userid() );
    if ( !pUser ) {
        LOG_ERR( "User does not exist, user id : %lu, seq id : %lu", oUserInfo.userid(), uSeqID );
        return ;
    }
    try {
        proc_login_res( *pUser, stReq, oRes );
    } catch ( Edc::BaseException& e ) {
        BASE_LOG_ERR( "error code : %d | %s", e.get_error_code(), e.what() );
        oRes.set_error( e.get_error_code() );
    } catch ( std::exception& e ) {
        LOG_ERR( "System error : %s", e.what() );
        oRes.set_error( -1 );
    }
    oRes.set_allocated_userinfo( stReq.release_userinfo() ); //设置用户信息
    GlobalMsgMgr::instance().send_message( pUser->get_socket_id(), cs::CS_LOGIN_RES, uSeqID, oRes );
}

void LoginMgr::proc_login_res( const GlobalUser& oUser, const ss::SSLoginRes& stReq, 
        cs::CSLoginRes& stRes ) const 
{
    stRes.set_error( 0 );
    auto pServer = GlobalServerMgr::instance().get_server_by_id( oUser.get_server_id() );
    if ( !pServer ) {
        LOG_ERR( "Server not found, server id : %lu", oUser.get_server_id() );
        stRes.set_error( -1 );
        return;
    }
    stRes.set_port( pServer->get_service_port() );
    stRes.set_address( pServer->get_bin_ip() );
    baseproto::UserInfo* pCSUser = stRes.mutable_userinfo();
    if ( !pCSUser ) {
        throw EdcLogException( -1, "Protobuf exception !" );
    }
    //TODO 此处可优化为std::move
    *pCSUser = stReq.userinfo();
}

void LoginMgr::handle_logout_res( uint32_t uSeqID, const ss::SSLogoutRes& stReq ) const noexcept {
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_id( stReq.userid() );
    if ( !pUser ) {
        //理论上不可能执行到这
        LOG_ERR( "User not found, user id : %lu", stReq.userid() );
        return;
    }
    //先保存退出方的SocketID
    uint64_t ullExitSocketID = pUser->get_socket_id();
    //判断请求退出的SocketID与用户当前绑定的SocketID是否一致
    if ( stReq.socketid() == ullExitSocketID ) {
        // 正常退出流程
        GlobalUserMgr::instance().update_socket_id( *pUser, 0 );
        cs::CSLogoutRes oRes;
        oRes.set_error( 0 );
        // 发送回包
        GlobalMsgMgr::instance().send_message( ullExitSocketID, cs::CS_LOGOUT_RES, uSeqID, oRes );
        GlobalMsgMgr::instance().disconnect_socket( ullExitSocketID ); //断开与客户端的连接
    } else {
        // 重复登录 : 先更新用户SocketID, 再发通知
        GlobalUserMgr::instance().update_socket_id( *pUser, stReq.socketid() );
        // 通知旧的连接登录被顶掉
        notify_repeat_login( ullExitSocketID, ullExitSocketID );
        // 断开旧连接
        GlobalMsgMgr::instance().disconnect_socket( ullExitSocketID );
        // 用户登录Service进程
        user_login_to_service( *pUser, uSeqID );
    }
}


void LoginMgr::proc_register_res( uint64_t ullClientSocketID, uint64_t uSeqID, int iRetCode ) {
    cs::CSRegisterRes oCSRes;
    oCSRes.set_error( iRetCode );
    GlobalMsgMgr::instance().send_message( ullClientSocketID, cs::CS_REGISTER_RES, uSeqID, oCSRes );
}


void LoginMgr::notify_repeat_login( uint32_t ullOldSocketID, uint64_t ullNewSocketID ) const noexcept {
    cs::CSRepeatLoginNotify oCSNotify;
    oCSNotify.set_address( ullNewSocketID );
    GlobalMsgMgr::instance().send_notify( ullOldSocketID, cs::CS_REPEAT_LOGIN_NOTIFY, oCSNotify );
}

}
