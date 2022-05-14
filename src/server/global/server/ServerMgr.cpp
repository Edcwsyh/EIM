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
#include "user/GlobalUser.hpp"
#include "user/GlobalUserMgr.hpp"
#include "ExceptionTools.h"
#include <algorithm>
#include <exception>
#include <memory>

typedef baseproto::UserMessage ForwardMsg;

namespace EIM {

void ServerMgr::init() noexcept {
    ServerActuator& oActuator = ServerActuator::instance();
    oActuator.register_message( ss::SS_REGIST_SERVER_REQ, std::make_unique<ss::SSRegisterServerReq>() );
    oActuator.register_message( ss::SS_FORWARD_REQ, std::make_unique<baseproto::UserMessage>() );
    oActuator.register_message( ss::SS_FORWARD_RES, std::make_unique<ss::SSForWardRes>() );
    oActuator.register_message( ss::SS_SYNC_USER_DATA_REQ, std::make_unique<ss::SSSycnUserDataReq>() );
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
    LOG_INFO( "Server info : { %s }", GlobalServerMgr::instance().debug_info().c_str() );
    GlobalMsgMgr::instance().send_message( ullSocketID, ss::SS_REGIST_SERVER_RES, uSeqID, oRes );
    // 注册时发生错误直接断开连接
    if ( oRes.error() ) {
        GlobalDispener::instance().disconnect_socketid( ullSocketID );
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
    GlobalServerMgr::instance().register_database( std::move( pServer ) );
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

// 处理转发请求
void ServerMgr::hanlde_forward_req( uint64_t ullSocketID, uint64_t uSeqID, baseproto::UserMessage& oMsg ) {
    ss::SSForWardRes oRes;
    int iRet = 0;
    exception_hanle(
        iRet, 
        proc_forward_req( ullSocketID, uSeqID, oMsg )
    );
    GlobalMsgMgr::instance().send_message( ullSocketID, ss::SS_FORWARD_RES, uSeqID, oRes );
}

int ServerMgr::proc_forward_req( uint64_t ullSocketID, uint64_t uSeqID,  baseproto::UserMessage& oMsg ) {
    switch ( oMsg.messagetype() ) {
        // 群聊消息预留扩展
        case ForwardMsg::USER_MSG_GROUP_CHAT:
        case ForwardMsg::USER_MSG_JOIN_GROUP:
            handle_group_forward( oMsg );
            return 0;
        default: break;
    }
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_id( oMsg.target() );
    if ( !pUser ) {
        LOG_ERR( "User not found, user id : %lu", oMsg.target() );
        return -1;
    }
    if ( pUser->get_server_id() ) {
        // 用户在线的情况
        GlobalServer* pServer = 
            GlobalServerMgr::instance().get_server_by_id( pUser->get_server_id() );
        if ( !pServer ) {
            LOG_ERR( "Server not found, server id : %lu", pUser->get_server_id() );
            return -1;
        }
        // 转发到对应的进程进行处理
        GlobalMsgMgr::instance().send_request( ullSocketID,  pServer->get_socket_id(), ss::SS_FORWARD_REQ, uSeqID, oMsg );
    } else {
        //用户不在线的情况, 转给数据库进程
        GlobalMsgMgr::instance().send_request( ullSocketID, GlobalDBMgr::instance().get_socket_id(), ss::SS_FORWARD_REQ, uSeqID, oMsg );
    }
    return 0;
}

void ServerMgr::handle_forward_res( uint64_t ullSocketID, uint64_t uSeqID, const ss::SSForWardRes& oRes ) 
{
    LOG_INFO ( "Forward res code : %d", oRes.error() );
}

// 处理群聊消息转发
void ServerMgr::handle_group_forward( baseproto::UserMessage& oMsg ) {
}

// 处理同步用户消息
void ServerMgr::handle_sync_user_data( uint64_t ullSocketID, uint64_t uSeqID, const ss::SSSycnUserDataReq& oReq ) 
{
    ss::SSSycnUserDataRes oRes;
    int iRet = 0;
    exception_hanle( iRet, proc_sync_user_data( oReq, oRes ) );
    oRes.set_error( iRet );
    GlobalMsgMgr::instance().send_message( ullSocketID, ss::SS_SYNC_USER_DATA_RES, uSeqID, oRes );
}

int ServerMgr::proc_sync_user_data( const ss::SSSycnUserDataReq& oReq, ss::SSSycnUserDataRes& oRes )
{
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_id( oReq.userinfo().userid() );
    if ( !pUser ) {
        LOG_ERR( "User not found, user id : %lu", oReq.userinfo().userid() );
    }
    pUser->from_protocol_modify( oReq.userinfo() );
    return 0;
}

}
