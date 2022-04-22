/*
    > File Name: GlobalConnect.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Wed Mar 30 13:41:03 2022
*/

#include "GlobalConnect.hpp"
#include "ConfigMgr.hpp"
#include "base/Singleton.hpp"
#include "BaseMsgMgr.hpp"
#include "network/Socket.hpp"
#include "ss_enum.pb.h"
#include "ss_server.pb.h"
#include "server/BaseServer.hpp"
#include "DBActuator.hpp"
#include "dbframework/DBDispenser.hpp"
#include <memory>

namespace DB {

GlobalConnect::GlobalConnect() {
    //读取配置文件中Global的IP与端口
    const std::string& oIp = Edc::ConfigMgr::instance().get_value( "Global.ip" );
    uint32_t uPort = Edc::ConfigMgr::instance().get_uvalue( "Global.port" );
    //保存SocketID并将注册Socket对象到MsgMgr中
    Edc::Socket oGlobalSocket( oIp, uPort );
    oGlobalSocket.set_tcp_keep_alive(); //开启tcp keep alive
    m_ullSocketID = Edc::Singleton<Edc::BaseMsgMgr>::instance().get_socket_id( oGlobalSocket );
    std::cout << "Request a connection to Global..."<< std::endl;
    oGlobalSocket.connect();
    DBDispener::instance().register_new_socket( std::move(oGlobalSocket) );
    //读取服务器密码
    m_oPassword = Edc::ConfigMgr::instance().get_value( "Global.password" );
}

void GlobalConnect::init() {
    // 注册协议
    DBActuator::instance().register_message( ss::SS_REGIST_SERVER_RES, std::make_unique<ss::SSRegisterServerRes>() );
    // 请求Global进行注册
    ss::SSRegisterServerReq oReq;
    oReq.set_password( m_oPassword );
    oReq.set_servertype( Edc::BaseServer::ENM_SERVER_DATABASE );
    oReq.set_port( Edc::ConfigMgr::instance().get_uvalue( "port" ) );
    std::cout << "Request registration to Global..." << std::endl;
    Edc::Singleton<Edc::BaseMsgMgr>::instance().send_request(0, m_ullSocketID, ss::SS_REGIST_SERVER_REQ, 0, oReq );
}

}
