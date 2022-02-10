/*
    > File Name: GlobalDispener.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月25日 星期二 17时15分48秒
*/

#include "GlobalDispener.hpp"
#include "GlobalMsgMgr.hpp"
#include "ConfigMgr.hpp"
#include "network/Socket.hpp"

namespace EIM {

void GlobalDispener::init() {
    Edc::ConfigMgr& stConfigMgr = Edc::ConfigMgr::instance();
    const std::string& strIp = stConfigMgr.get_value("ip");
    int iPort = stConfigMgr.get_ivalue("port");
    m_oServer = std::move( Edc::Socket( strIp, iPort ) );
    m_oEPollMgr.register_event( EPOLLIN | EPOLLET, m_oServer );
}

void GlobalDispener::handle_connect_request( Edc::Socket& oServer ) {
    //将client Socket放到MgsMgr当中
    Edc::Socket& oClient = GlobalMsgMgr::instance().add_socket( std::move( oServer.accept() ) );
    m_oEPollMgr.register_event( EPOLLIN | EPOLLET, oClient );
}

void GlobalDispener::disconnect( Edc::Socket* socket ) {
    m_oEPollMgr.delete_event( *socket ); //从epoll中删除
    GlobalMsgMgr::instance().delete_socket( *socket ); //从消息管理器当中删除
}

}
