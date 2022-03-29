/*
    > File Name: ServerMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年03月23日 星期三 14时26分45秒
*/

#include "ServerMgr.hpp"
#include "exception/EdcBaseException.hpp"
#include "framework/GlobalServer.hpp"
#include "framework/GlobalServerMgr.hpp"
#include "database/GlobalDBMgr.hpp"
#include "log/LogMgr.hpp"
#include "server/ServerActuator.hpp"
#include "ss_server.pb.h"
#include "ss_enum.pb.h"
#include "framework/GlobalMsgMgr.hpp"
#include <algorithm>
#include <exception>
#include <memory>

namespace EIM {

void ServerMgr::init() noexcept {
    ServerActuator& oActuator = ServerActuator::instance();
    oActuator.register_message( ss::SS_REGIST_SERVER_REQ, std::make_unique<ss::SSRegisterServerReq>() );
}

void ServerMgr::handle_register_req( uint32_t uSeqID, uint64_t ullSocketID, const ss::SSRegisterServerReq& oReq ) {
    ss::SSRegisterServerRes oRes;
    int iRet = 0;
    try {
        iRet = proc_register( oReq, oRes, ullSocketID);
        oRes.set_retcode( iRet );
    } catch ( Edc::BaseException& e ) {
        e.exec();
        oRes.set_retcode( e.get_error_code() );
    } catch ( std::exception& e ) {
        LOG_ERR( "std error : %s", e.what() );
        oRes.set_retcode( -1 );
    }
    GlobalMsgMgr::instance().send_message( ullSocketID, ss::SS_REGIST_SERVER_RES, uSeqID, oRes );
}


int ServerMgr::proc_register( const ss::SSRegisterServerReq& oReq, ss::SSRegisterServerRes oRes, uint64_t ullSocketID ) 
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
    switch ( oReq.servertype() ) {
        case GlobalServer::ENM_SERVER_DATABASE : 
            return register_database_server( std::move( pServer ) );
        case GlobalServer::ENM_SERVER_SERVICE : 
            GlobalServerMgr::instance().register_server( std::move( pServer ) );
            break;
        default:
            LOG_ERR( "Refused to register this type of server, server type : %u, socket id : %lu", 
                    oReq.servertype(), ullSocketID );
            return ERR_SERVER_TYPE;
    }
    return 0;
}

int ServerMgr::register_database_server( std::unique_ptr<GlobalServer>&& pServer ) {
    if ( GlobalDBMgr::instance().get_socket_id() ) {
        LOG_ERR( "Server registered!, server id : %lu : %lu", 
                GlobalDBMgr::instance().get_socket_id(), pServer->get_socket_id() );
        return ERR_SERVER_ALREADY_EXIST;
    }
    GlobalDBMgr::instance().register_database( pServer->get_socket_id() );
    GlobalServerMgr::instance().register_server( std::move( pServer ) );
    // Database进程注册完成后初始化GlobalDbMgr
    return 0;
}

}
