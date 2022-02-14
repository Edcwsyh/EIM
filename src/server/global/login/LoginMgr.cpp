/*
    > File Name: LoginMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月26日 星期三 14时38分33秒
*/

#include "BaseServer.hpp"
#include "LoginActuator.hpp"
#include "LoginMgr.hpp"
#include "base_user.pb.h"
#include "cs_enum.pb.h"
#include "exception/EdcBaseException.hpp"
#include "exception/LogException.hpp"
#include "framework/GlobalServer.hpp"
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
    oActuator.register_message( cs::CS_REGISTER_REQ, new cs::CSRegisterReq);
    oActuator.register_message( cs::CS_LOGIN_REQ, new cs::CSLoginReq);
    oActuator.register_message( cs::CS_LOGOUT_REQ, new cs::CSLogoutReq);
}

//注册请求
void LoginMgr::handle_register_req( uint32_t uSeqID, uint64_t ullSocketID, const cs::CSRegisterReq& stReq ) 
{
    //先判断账号是否重复注册
    cs::CSRegisterRes stRes;
    int iRet = proc_register( stReq, stRes, uSeqID );
    //若发生错误, 则填充并回包
    if ( iRet ) {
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
int LoginMgr::proc_register( const cs::CSRegisterReq& oCSReq, cs::CSRegisterRes& oCSRes, uint32_t uSeqID ) {
    auto oUserInfo = oCSReq.userinfo();
    //先查找是否存在相同的用户
    GlobalUser* pUser = 
        GlobalUserMgr::instance().get_user_by_account( oUserInfo.account() );
    if ( pUser ) {
        LOG_ERR( "Register fail, account already exist, account : %s", 
                oUserInfo.account().c_str() );
        return ERR_EXIST_USER;
    }
    //先新增一User对象(占位), 后续注册完成后完善信息
    std::unique_ptr<GlobalUser> pNewUser( new GlobalUser );
    pNewUser->set_account( oUserInfo.account() );
    GlobalUserMgr::instance().insert_user( std::move( pNewUser ) );
    //TODO 请求数据库注册新的用户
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
        int iRet = user_logout( uSeqID, *pUser );
        if ( iRet ) {
            LOG_ERR( "%s | User offline failure, error code : %d", pUser->debug_info().c_str(), iRet );
            return iRet;
        }
    }
    //将SocketID与用户绑定
    pUser->set_socket_id( ullSocketID );
    //校验成功发送登录请求到Service上
    user_login_to_service( uSeqID, pUser->get_userid() );
    return 0;
}


//处理登出请求实体 预留该函数，方便后续扩展
int LoginMgr::proc_logout( GlobalUser& oUser, const cs::CSLogoutReq& oCSReq, cs::CSLogoutRes& oCSRes, uint32_t uSeqID ) {
    return user_logout( uSeqID, oUser );
}

void LoginMgr::user_login_to_service( uint32_t uSeqID, uint64_t ullUserID ) {
    ss::SSLoginReq ssReq;
    ssReq.set_userid( ullUserID );
    GlobalServer& oService = GlobalServerMgr::instance().get_server();
    GlobalMsgMgr::instance().send_request( oService.get_socket_id(), ss::SS_LOGIN_REQ, uSeqID, ssReq );
}

int LoginMgr::user_logout( uint32_t uSeqID, GlobalUser& oUser ) {
    if ( !oUser.get_server_id() ) {
        LOG_ERR( "%s | User not logged in!" );
        return ERR_USER_NOT_LOGIN;
    }
    // 请求Service进程退出登录
    ss::SSLogoutReq ssReq;
    ssReq.set_userid( oUser.get_userid() );
    GlobalServer& oService = GlobalServerMgr::instance().get_server_by_id( oUser.get_server_id() );
    GlobalMsgMgr::instance().send_request( oService.get_socket_id(), ss::SS_LOGOUT_REQ, uSeqID, ssReq );
    return 0;
}

void LoginMgr::handle_login_res( uint32_t uSeqID, const ss::SSLoginRes& stReq ) const noexcept {
    //TODO 继续完善
    try {
        proc_login_res( stReq );
    } catch ( Edc::BaseException& e ) {
        LOG_ERR( "error code : %d | %s", e.get_error_code(), e.what() );
    } catch ( std::exception& e ) {
        LOG_ERR( "System error : %s", e.what() );
    }
}

}
