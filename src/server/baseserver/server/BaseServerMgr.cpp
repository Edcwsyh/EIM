/*
    > File Name: BaseServerMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月12日 星期六 15时12分16秒
*/

#include "BaseServerMgr.hpp"
#include "BaseServer.hpp"
#include "exception/LogException.hpp"
#include "ConfigMgr.hpp"
#include "log/LogMgr.hpp"
#include <algorithm>
#include <bits/unique_lock.h>
#include <cstdio>
#include <memory>
#include <sstream>
#include <string>

namespace Edc {

void BaseServerMgr::init() {
    m_password = ConfigMgr::instance().get_value( "server.password" );
    init_after();
}

BaseServer* BaseServerMgr::get_server_by_id( uint64_t ullServerID ) {
    auto oTarget = m_oMaskMap.find( ullServerID );
    if ( m_oMaskMap.end() == oTarget ) {
        return nullptr;
    }
    return oTarget->second.get();
}

void BaseServerMgr::remove_server( const uint64_t ullServerID ) noexcept {
    auto oTarget = m_oMaskMap.find( ullServerID );
    if ( oTarget == m_oMaskMap.end() ) {
        // 未找到服务器
        LOG_ERR( "Server not found, server id : %lu", ullServerID );
        return;
    }
    // 先关闭套接字连接
    close_server_socket( oTarget->second->get_socket_id() );
    // 先移除列表中的元素
    LOG_INFO ( "Erase server list, server id : { %s }", oTarget->second->debug_info().c_str() );
    m_oServerList.erase( m_oServerList.begin() + oTarget->second->get_index() );
    // 若移除的元素数为0则表示该ID未被注册
    LOG_INFO ( "Erase server map, server id : { %s }", oTarget->second->debug_info().c_str() );
    m_oMaskMap.erase( oTarget );
}

std::string BaseServerMgr::debug_info() const noexcept {
    std::stringstream ss;
    ss << "Server debug info : entry list size : " << m_oServerList.size();
    ss << ", mask set size : " << m_oMaskMap.size();
    ss << ", entry list id : { ";
    for ( auto& pServer : m_oServerList ) {
        ss << pServer->get_server_id() << ',';
    }
    ss << " } mask set id : { ";
    for ( auto& [ullServerID, _] : m_oMaskMap ) {
        ss << ullServerID << ',';
    }
    ss << "}";
    return std::move( ss.str() );
}

void BaseServerMgr::register_server( std::unique_ptr<BaseServer> pServer ) {
    if ( nullptr == pServer ) {
        throw EdcLogException( -1, "Pointer is null!" );
    }
    BaseServer* pBaseServer = pServer.get();
    pServer->set_index( m_oServerList.size() );
    m_oServerList.push_back( pBaseServer );
    auto oRes = m_oMaskMap.insert( std::make_pair( pBaseServer->get_server_id(), std::move( pServer ) ) );
    if ( !oRes.second ) {
        throw EdcLogException( 
            FrameworkError::ERROR_SERVER_ALREADY_REGISTER, 
            "The server is registered, server id : %lu, old server type :%u", 
            pBaseServer->get_server_id(), pBaseServer->get_server_type()
        );
    }
}

void BaseServerMgr::event_server_wight_change( BaseServer& oServer ) {
    int64_t illListSize = m_oServerList.size(); //获取当前列表大小
    // 先判断Server对象的index是否异常
    if ( oServer.get_index() < 0 || oServer.get_index() >= illListSize ) {
        LOG_ERR( "Server index exception!, server info { %s }, server list size : %u", 
            oServer.debug_info().c_str(), m_oServerList.size() );
        return;
    }
    // 获取Server对象在ServerList的实体指针
    BaseServer** pEntry = &m_oServerList[ oServer.get_index() ];
    // 先判断前驱
    if ( oServer.get_index() > 0 ) {
        BaseServer** pPrev = &m_oServerList[ oServer.get_index() - 1 ];
        if ( (*pPrev)->get_weight() > oServer.get_weight() ) {
            LOG_INFO( "ServerList change , swap : { %s } and { %s }", 
                oServer.debug_info().c_str(), (*pPrev)->debug_info().c_str() );
            // 交换两个Server对象的Index
            uint32_t uTmpIndex = oServer.get_index();
            oServer.set_index( (*pPrev)->get_index() );
            (*pPrev)->set_index( uTmpIndex );
            // 交互列表中的地址
            std::swap( *pEntry, *pPrev );
            return;
        }
    }
    // 判断后继
    if ( oServer.get_index() < illListSize - 1 ) {
        BaseServer** pNext = &m_oServerList[ oServer.get_index() + 1 ];
        if ( (*pNext)->get_weight() < oServer.get_weight() ) {
            LOG_INFO( "ServerList change , swap : { %s } and { %s }", 
                oServer.debug_info().c_str(), (*pNext)->debug_info().c_str() );
            // 交换两个Server对象的Index
            uint32_t uTmpIndex = oServer.get_index();
            oServer.set_index( (*pNext)->get_index() );
            (*pNext)->set_index( uTmpIndex );
            // 交互列表中的地址
            std::swap( *pEntry, *pNext );
            return;
        }
    }
    LOG_INFO( "ServerList no change, server : { %s }", oServer.debug_info().c_str() );
}

}
