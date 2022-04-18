/*
    > File Name: ServerMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年03月23日 星期三 14时26分45秒
*/

#include "ServerMgr.hpp"
#include "BaseServer.hpp"
#include "base_user.pb.h"
#include "base_user_message.pb.h"
#include "exception/EdcBaseException.hpp"
#include "framework/GlobalServer.hpp"
#include "framework/GlobalServerMgr.hpp"
#include "database/GlobalDBMgr.hpp"
#include "log/LogMgr.hpp"
#include "network/Socket.hpp"
#include "server/ServerActuator.hpp"
#include "ss_database.pb.h"
#include "ss_server.pb.h"
#include "ss_enum.pb.h"
#include "framework/GlobalMsgMgr.hpp"
#include "framework/GlobalDispener.hpp"
#include "user/GlobalUserMgr.hpp"
#include <algorithm>
#include <exception>
#include <memory>

typedef baseproto::UserMessage ForwardMsg;

namespace EIM {

void ServerMgr::init() noexcept {
    ServerActuator& oActuator = ServerActuator::instance();
    oActuator.register_message( ss::SS_REGIST_SERVER_REQ, std::make_unique<ss::SSRegisterServerReq>() );
    oActuator.register_message( ss::SS_FORWARD_REQ, std::make_unique<baseproto::UserMessage>() );
    oActuator.register_message( ss::SS_QUERY_SYSTEM_INFO_RES, std::make_unique<ss::SSQuerySystemInfoRes>() );
}

void ServerMgr::handle_register_req( uint32_t uSeqID, uint64_t ullSocketID, const ss::SSRegisterServerReq& oReq ) {
    ss::SSRegisterServerRes oRes;
    int iRet = 0;
    try {
        iRet = proc_register( oReq, oRes, ullSocketID);
        oRes.set_error( iRet );
    } catch ( Edc::BaseException& e ) {
        e.exec();
        oRes.set_error( e.get_error_code() );
    } catch ( std::exception& e ) {
        LOG_ERR( "std error : %s", e.what() );
        oRes.set_error( -1 );
    }
    LOG_INFO( "Send message : { %s }", oRes.ShortDebugString().c_str() );
    GlobalMsgMgr::instance().send_message( ullSocketID, ss::SS_REGIST_SERVER_RES, uSeqID, oRes );
    // 注册时发生错误直接断开连接
    if ( oRes.error() ) {
        GlobalDispener::instance().disconnect( ullSocketID );
    }
}


int ServerMgr::proc_register( const ss::SSRegisterServerReq& oReq, ss::SSRegisterServerRes& oRes, uint64_t ullSocketID ) 
{
    //验证请求是否合法
    if ( GlobalServerMgr::instance().get_server_password() != oReq.password() ) {
        LOG_ERR( "Failed to register the server. Authentication failed, req password : %s", oReq.password().c_str() );
        LOG_DBG( "My password : %s", GlobalServerMgr::instance().get_server_password().c_str() );
        return ERR_PASSWORD;
    }
    std::unique_ptr<GlobalServer> pServer = std::make_unique<GlobalServer>();
    pServer->set_server_id( ullSocketID );
    pServer->set_server_type( oReq.servertype() );
    pServer->set_service_port( oReq.port() );
    switch ( oReq.servertype() ) {
        case GlobalServer::ENM_SERVER_DATABASE : 
            return register_database_server( std::move( pServer ), oRes );
        case GlobalServer::ENM_SERVER_SERVICE : 
            return register_service_server( std::move( pServer ), oRes );
        default:
            LOG_ERR( "Refused to register this type of server, server type : %u, socket id : %lu", 
                    oReq.servertype(), ullSocketID );
            return ERR_SERVER_TYPE;
    }
    return 0;
}

int ServerMgr::register_database_server( std::unique_ptr<GlobalServer>&& pServer, ss::SSRegisterServerRes& oRes ) {
    if ( GlobalDBMgr::instance().get_socket_id() ) {
        LOG_ERR( "Server registered!, server id : %lu, server info : %s", 
                GlobalDBMgr::instance().get_socket_id(), pServer->debug_info().c_str() );
        return ERR_SERVER_ALREADY_EXIST;
    }
    GlobalDBMgr::instance().register_database( pServer->get_socket_id() );
    LOG_INFO( "Database registration succeeded!, server info : %s", pServer->debug_info().c_str() );
    //测试服务器的是否能够正常连接
    test_server_connect( *pServer );
    //注册到global的服务器管理模块, 此步要放到最后
    GlobalServerMgr::instance().register_server( std::move( pServer ) );
    return 0;
}


int ServerMgr::register_service_server( std::unique_ptr<GlobalServer>&& pServer, ss::SSRegisterServerRes& oRes ) 
{
    if ( GlobalServerMgr::instance().get_server_by_id( pServer->get_server_id() ) ) {
        LOG_ERR( "Server register! server info : %s", pServer->debug_info().c_str() );
        return ERR_SERVER_ALREADY_EXIST;
    }
    // 检测是否已经注册Database Server, 有的话填充相关信息
    GlobalServer* pDatabaseServer = GlobalServerMgr::instance().get_server_by_id( GlobalDBMgr::instance().get_socket_id() );
    if ( pDatabaseServer ) {
        oRes.set_port( pDatabaseServer->get_service_port() );
        oRes.set_ipaddress( pDatabaseServer->get_bin_ip() );
        LOG_INFO( "Database server info : %s", pDatabaseServer->debug_info().c_str() );
    } else {
        LOG_ERR( "Not found server server id : %lu", GlobalDBMgr::instance().get_socket_id() );
    }
    LOG_INFO( "Service register succeeded server info : %s", pServer->debug_info().c_str() );
    //测试服务器的是否能够正常连接
    test_server_connect( *pServer );
    //注册到global的服务器管理模块, 此步要放到最后
    GlobalServerMgr::instance().register_server( std::move( pServer ) );
    return 0;
}

void ServerMgr::test_server_connect( Edc::BaseServer& oServer ) {
    Edc::Socket oServerConnect( oServer.get_service_port(), oServer.get_bin_ip() );
    LOG_INFO("Start test server connect,  server info { %s },  connect info : { %s }", 
        oServer.debug_info().c_str(), oServerConnect.debug_info().c_str() );
    oServerConnect.connect();
    LOG_WAR( "Server connect success, server info : { %s }, connect info : { %s }", 
        oServer.debug_info().c_str(), oServerConnect.debug_info().c_str() );
}


void ServerMgr::hanlde_forward_req( baseproto::UserMessage& oMsg ) {
    switch ( oMsg.messagetype() ) {
        // 群聊的消息
        case ForwardMsg::USER_MSG_GROUP_CHAT:
        case ForwardMsg::USER_MSG_JOIN_GROUP:
            handle_group_forward( oMsg );
    }
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_id( oMsg.target() );
    if ( !pUser ) {
        LOG_ERR( "User not found, user id : %lu", oMsg.target() );
        return;
    }
    if ( pUser->get_server_id() ) {
        // 用户在线的情况
        GlobalServer* pServer = 
            GlobalServerMgr::instance().get_server_by_id( pUser->get_server_id() );
        if ( !pServer ) {
            LOG_ERR( "Server not found, server id : %lu", pUser->get_server_id() );
            return;
        }
        // 转发到对应的进程进行处理
        GlobalMsgMgr::instance().send_request( pServer->get_socket_id(), ss::SS_FORWARD_REQ, 0, oMsg );
    } else {
        //用户不在线的情况, 保存到数据库
        baseproto::UserInfo oPBUser;
        pUser->to_protocol_user( oPBUser );
        GlobalDBMgr::instance().save_user_to_database( oPBUser );
    }
}

// 处理群聊消息转发
void ServerMgr::handle_group_forward( baseproto::UserMessage& oMsg ) {
}

//查询系统信息(初始化系统)
void ServerMgr::init_system_info() {
    ss::SSQuerySystemInfoReq oReq;
    GlobalMsgMgr::instance().send_request( GlobalDBMgr::instance().get_socket_id(), ss::SS_QUERY_SYSTEM_INFO_REQ, 0, oReq);
}


// 处理查询系统信息结果
void ServerMgr::handle_query_system_info( const ss::SSQuerySystemInfoRes& oRes ) {
    if ( !oRes.has_sysinfo() ) {
        LOG_ERR( "System info is empty!" );
        return;
    }
    m_ullCurUserID = oRes.sysinfo().curuserid();
    m_ullCurGroupID = oRes.sysinfo().curgrouupid();
}

}
