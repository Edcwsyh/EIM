/*
    > File Name: GlobalConnect.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月06日 星期三 14时26分01秒
*/

#include "GlobalConnect.hpp"
#include "ConfigMgr.hpp"
#include "base/Singleton.hpp"
#include "log/LogMgr.hpp"
#include "network/Socket.hpp"
#include "FrameworkMgr.hpp"
#include "BaseMsgMgr.hpp"
#include "ServiceDispenser.hpp"
#include "ss_server.pb.h"
#include "ss_enum.pb.h"
#include "server/BaseServer.hpp"
#include "DatabaseConnect.hpp"
#include "ServerActuator.hpp"
#include <memory>

namespace Service {

GlobalConnect::GlobalConnect() {
    auto& sIp = Edc::ConfigMgr::instance().get_value( "Global.ip" );
    uint32_t uPort = Edc::ConfigMgr::instance().get_uvalue( "Global.port" );
    Edc::Socket oGlobalSocket( sIp, uPort );
    oGlobalSocket.set_tcp_keep_alive(); //开启tcp keep alive;
    m_ullSocketID = Edc::Singleton<Edc::BaseMsgMgr>::instance().get_socket_id( oGlobalSocket );
    std::cout << "Request a connection to Global..." << std::endl;
    oGlobalSocket.connect();
    ServiceDispenser::instance().register_new_socket( std::move( oGlobalSocket ) );
}

void GlobalConnect::init() {
    ServerActuator::instance().register_message( ss::SS_REGIST_SERVER_RES, std::make_unique<ss::SSRegisterServerRes>() );
}

void GlobalConnect::connect_to_global() {
    ss::SSRegisterServerReq oReq;
    oReq.set_password( Edc::ConfigMgr::instance().get_value( "Global.password" ) );
    oReq.set_servertype( Edc::BaseServer::ENM_SERVER_SERVICE );
    oReq.set_port( Edc::ConfigMgr::instance().get_uvalue( "port" ) );
    std::cout << "Request registration to Global..." << std::endl;
    Edc::Singleton<Edc::BaseMsgMgr>::instance().send_request( 0, m_ullSocketID, ss::SS_REGIST_SERVER_REQ, 0, oReq );
}

void GlobalConnect::hanle_register_server( const ss::SSRegisterServerRes& oRes ) {
    if ( oRes.error() ) {
        LOG_ERR( "Failed to register the server, error code : %d", oRes.error() );
        return;
    }
    LOG_INFO( "The connection to Global succeeded, global return data : { %s }", oRes.ShortDebugString().c_str() );
    DatabaseConnect::instance().set_database_address( oRes.ipaddress(), oRes.port() ); //设置地址数据
    DatabaseConnect::instance().connect_to_database(); //连接到数据库
}

}
