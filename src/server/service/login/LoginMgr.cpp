/*
    > File Name: LoginMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月11日 星期一 14时25分46秒
*/

#include "LoginMgr.hpp"
#include "DatabaseConnect.hpp"
#include "User.hpp"
#include "UserMgr.hpp"
#include "ExceptionTools.h"
#include "base_user.pb.h"
#include "cs_login.pb.h"
#include "log/LogMgr.hpp"
#include "ss_database.pb.h"
#include "ss_login.pb.h"
#include "ss_enum.pb.h"
#include "ServiceMsgMgr.h"
#include "ServiceDBMgr.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include "LoginActuator.hpp"
#include "cs_enum.pb.h"
#include "GlobalConnect.hpp"
#include "ServiceDBMgr.hpp"
#include "MessageMgr.hpp"

namespace Service {

void LoginMgr::init() {
    auto& oActuator = LoginActuator::instance();
    oActuator.register_message( ss::SS_LOGIN_REQ, std::make_unique<ss::SSLoginReq>() );
    oActuator.register_message( ss::SS_QUERY_SINGLE_USER_RES, std::make_unique<ss::SSQuerySingleUserRes>() );
    oActuator.register_message( ss::SS_LOGOUT_REQ, std::make_unique<ss::SSLogoutReq>() );
    oActuator.register_message( ss::SS_LOGOUT_RES, std::make_unique<ss::SSLogoutRes>() );
    oActuator.register_message( cs::CS_USER_INIT_REQ, std::make_unique<cs::CSUserInitReq>() );
    oActuator.register_message( cs::CS_LOGOUT_REQ, std::make_unique<cs::CSLogoutReq>() );
    oActuator.register_message( cs::CS_LOGOUT_RES, std::make_unique<cs::CSLogoutRes>() );
}

//处理登录请求
void LoginMgr::hanle_login_req( uint64_t ullSocketID, uint64_t uSeqID, const ss::SSLoginReq& oReq ) {
    ss::SSLoginRes oRes;
    int iRetCode = 0;
    exception_hanle( 
        iRetCode, 
        proc_login_req( ullSocketID, uSeqID,  oReq, oRes )
    );
    oRes.set_error( iRetCode );
    oMsgMgr.send_message( ullSocketID, ss::SS_LOGIN_RES, uSeqID, oRes );
}

//登录请求实体
int LoginMgr::proc_login_req( uint64_t ullSocketID, uint32_t uSeqID, const ss::SSLoginReq& oReq, ss::SSLoginRes& oRes ) {
    //检测UserMgr是否已存在该用户
    if ( UserMgr::instance().get_user_by_id( oReq.userid() ) ) {
        LOG_ERR( "The user has logged in, user id : %lu", oReq.userid() );
        return -1;
    }
    // 先添加验证信息
    uint32_t uVerifyKey = random();
    uint64_t ullVerifyKey = ( ( (uint64_t)oReq.ipaddress() << 32 ) | uVerifyKey );
    m_oVerifyInfo[oReq.userid()] = ullVerifyKey;
    oRes.set_userid( oReq.userid() );
    oRes.set_verifykey( ullVerifyKey );
    return 0;
}


// 处理查询用户结果
void LoginMgr::handle_query_user( uint64_t ullSocketID, uint64_t uSeqID, ss::SSQuerySingleUserRes& oReq ) {
    cs::CSUserInitRes oRes;
    oRes.set_error( oReq.error() );
    if ( oReq.error() ) {
        LOG_ERR( "The Database process has an error, socket id : %lu, error code : %d", 
            ullSocketID, oReq.error() );
        oMsgMgr.send_message( ullSocketID, cs::CS_USER_INIT_RES, uSeqID, oRes );
        return;
    }
    {
        auto pUser = std::make_unique<User>();
        pUser->from_protocol_user( oReq.user() );
        pUser->set_socketid( ullSocketID ); //绑定用户的SocketID
        auto pPBUser = oRes.mutable_userinfo();
        if ( !pPBUser ) {
            LOG_ERR( "Protobuf exception" );
            oRes.set_error( -1 );
            oMsgMgr.send_message( ullSocketID, cs::CS_USER_INIT_RES, uSeqID, oRes );
            return;
        }
        pUser->to_protocol_user( *pPBUser );
        pPBUser->clear_passowrd(); //删除密码信息
        // 将持久消息保存到用户身上
        //新增用户到UserMgr
        UserMgr::instance().insert_user( std::move( pUser ) );
    }
    // 发送消息告知客户端登录成功
    oMsgMgr.send_message( ullSocketID, cs::CS_USER_INIT_RES, uSeqID, oRes );
    // 开始处理用户的离线消息
    // 先处理持久化消息
    for ( auto oMessage : oReq.user().bindata().persistentmsg() ) {
        MessageMgr::instance().handle_message( oMessage );
    }
    // 处理临时消息
    for ( auto& oMessage : oReq.user().msgbindata().messagelist() ) {
        MessageMgr::instance().handle_message( oMessage );
    }
}

// 处理客户端退出登录请求
void LoginMgr::handle_client_logout_req( User& oUser, uint64_t uSeqID, const cs::CSLogoutReq& oReq ) {
    int iRetCode = 0;
    uint64_t ullSocketID = oUser.get_socketid();
    exception_hanle( 
        iRetCode, 
        proc_user_logout( oUser )
    );
    cs::CSLogoutRes oRes;
    oRes.set_error( iRetCode );
    oMsgMgr.send_message( ullSocketID, cs::CS_LOGOUT_RES, uSeqID, oRes );
}

// 处理服务器退出登录请求
void LoginMgr::handle_server_logout_req( uint64_t uSeqID, const ss::SSLogoutReq& oReq ) {
    int iRetCode = 0;
    User* pUser = UserMgr::instance().get_user_by_id( oReq.userid() );
    // 先通知用户异地登录
    if ( pUser ) {
        {
            cs::CSRepeatLoginNotify oNotify;
            oNotify.set_address( oReq.socketid() >> 32 );
            oMsgMgr.send_notify( pUser->get_socketid(), cs::CS_REPEAT_LOGIN_NOTIFY, oNotify );
        }
        exception_hanle( 
            iRetCode, 
            proc_user_logout( *pUser )
        );
    } else {
        LOG_ERR( "The user is offline. user id : %lu", oReq.userid() );
        iRetCode = -1;
    }
    ss::SSLogoutRes oRes;
    oRes.set_error( iRetCode );
    oRes.set_socketid( oReq.socketid() );
    oRes.set_userid( oReq.userid() );
    oMsgMgr.send_message( GlobalConnect::instance().get_socket_id(), ss::SS_LOGOUT_RES, uSeqID, oRes );
}


// 实体退出登录函数( 注:执行该函数后oUser对象将失效 )
int LoginMgr::proc_user_logout( User& oUser ) {
    // 先将保存用户数据
    ServiceDBMgr::instance().save_user( oUser );
    ss::SSLogoutReq oReq;
    oReq.set_userid( oUser.get_userid() );
    // 同步用户状态到Global进程
    oMsgMgr.send_request( 0, GlobalConnect::instance().get_socket_id(), ss::SS_LOGOUT_REQ, 0, oReq );
    //删除UserMgr中的对象
    UserMgr::instance().erase_user( oUser.get_userid() );
    return 0;
}

// 处理用户初始化请求
void LoginMgr::handle_user_init_req( uint64_t ullSocketID, uint64_t uSeqID, const cs::CSUserInitReq& oReq ) {
    cs::CSUserInitRes oRes;
    int iRetCode = 0;
    exception_hanle(
        iRetCode, 
        proc_user_init( ullSocketID, uSeqID,  oReq, oRes )
    );
    // 这里只有在发生错误的情况下才进行回包
    if ( iRetCode ) {
        oRes.set_error( iRetCode );
        oMsgMgr.send_message( ullSocketID, cs::CS_USER_INIT_RES, uSeqID, oRes );
    }
}

// 用户初始化实体
int LoginMgr::proc_user_init( uint64_t ullSocketID, uint64_t uSeqID, const cs::CSUserInitReq& oReq, cs::CSUserInitRes& oRes ) {
    uint64_t ullVerifyKey = ullSocketID >> 32 << 32 | oReq.verifykey(); //得到IP地址
    if ( m_oVerifyInfo[oReq.userid()] != ullVerifyKey ) {
        uint64_t uServerKey = m_oVerifyInfo[oReq.userid()];
        LOG_ERR( "User initialization authentication failed, userid : %lu, server : { ip data : %u, verify code : %u }, client req : { ip data : %u, verify code : %u }", 
        oReq.userid(), uServerKey >> 32, (uint32_t)uServerKey, 
        ullVerifyKey >> 32, (uint32_t)ullVerifyKey );
        return -1;
    }
    m_oVerifyInfo[oReq.userid()] = 0;
    // 请求到Database拉取用户数据
    ss::SSQuerySingleUserReq oSSReq;
    oSSReq.set_userid( oReq.userid() );
    oMsgMgr.send_request( ullSocketID, DatabaseConnect::instance().get_socket_id(), ss::SS_QUERY_SINGLE_USER_REQ, uSeqID, oSSReq );
    return 0;
}

// 处理同步用户状态到Global的结果
void LoginMgr::hanlde_sync_user_to_global_res( const ss::SSLogoutRes& oRes ) {
    if ( oRes.error() ) {
        LOG_ERR( "Failed to synchronize user status, error code : %d", oRes.error() );
    } else {
        LOG_INFO( "Succeeded in synchronizing user status" );
    }
}

}
