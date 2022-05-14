/*
    > File Name: GlobalServerMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月14日 星期一 10时52分34秒
*/

#include "GlobalServerMgr.hpp"
#include "BaseServer.hpp"
#include "framework/GlobalServer.hpp"
#include "GlobalMsgMgr.hpp"
#include "log/LogMgr.hpp"
#include <list>
#include <map>
#include <memory>
#include <utility>

namespace EIM {

GlobalServer& GlobalServerMgr::get_server() {
    return dynamic_cast<GlobalServer&>( **m_oServerList.begin() );
}

GlobalServer* GlobalServerMgr::get_server_by_id( uint64_t ullServerID ) const {
    auto oTarget = m_oMaskMap.find( ullServerID );
    if ( m_oMaskMap.end() == oTarget ) {
        return nullptr;
    }
    return dynamic_cast<GlobalServer*>( oTarget->second.get() );
}

void GlobalServerMgr::close_server_socket( uint64_t ullSocketID ) {
    GlobalMsgMgr::instance().disconnect_socket( ullSocketID );
}

void GlobalServerMgr::event_user_login( Edc::BaseServer& oServer ) {
    // 目前的服务器权重为用户的数量, 后续根据具体情况优化
    oServer.weight_increase( 1 );
    event_server_wight_change( oServer );
}

void GlobalServerMgr::event_user_logout( Edc::BaseServer& oServer ) {
    oServer.weight_increase( -1 );
    event_server_wight_change( oServer );
}


void GlobalServerMgr::register_database( std::unique_ptr<GlobalServer> pDatabase ) {
    if ( nullptr != m_pDatabase ) {
        LOG_ERR( "The database registration process is duplicate, already : { %s }, new : { %s }", 
            m_pDatabase->debug_info().c_str(), pDatabase->debug_info().c_str() );
    }
    m_pDatabase = std::move( pDatabase );
    // 插入ID表
    auto oInRes = 
        m_oMaskMap.insert( std::make_pair( m_pDatabase->get_socket_id(), m_pDatabase.get() ) );
    if ( !oInRes.second ) {
        LOG_ERR( "The database registration process is duplicate, already : { %s }, new : { %s }", 
            oInRes.first->second->debug_info().c_str(), m_pDatabase->debug_info().c_str() );
    }
    return;
}

}
