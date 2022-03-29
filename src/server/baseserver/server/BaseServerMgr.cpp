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
#include <cstdio>
#include <sstream>

namespace Edc {

void BaseServerMgr::init() {
    m_password = ConfigMgr::instance().get_value( "server.password" );
    init_after();
}

BaseServer& BaseServerMgr::get_base_server() {
    //TODO 当前策略 : 循环遍历链表返回服务器
    //     存在问题 :
    //     新加入的服务器无法与旧服务器实现负载均衡，待优化，现在能跑就行....
    if ( m_oServerList.empty() ) {
        throw EdcLogException( 
            FrameworkError::ERROR_SERVER_LIST_EMPTY, 
            "Server list is empty !" 
        );
    }
    if ( m_oServerList.end() == m_pIter ) {
        m_pIter = m_oServerList.begin();
    }
    return **m_pIter++;
}

void BaseServerMgr::remove_server( const uint64_t ullServerID ) noexcept {
    //若列表为空, 则什么也不做
    if ( m_oServerList.empty() ) {
        LOG_WAR( "Failed to delete the server. The list is empty, delete server : %lu", 
            ullServerID );
        return;
    }
    // 若移除的元素数为0则表示该ID未被注册
    if ( !m_oMaskMap.erase( ullServerID ) ) {
        LOG_WAR( "The server is not registered, server id : %lu", ullServerID );
        return;
    }
    // 遍历服务器实体列表并删除
    for ( auto iter = m_oServerList.begin(); iter != m_oServerList.end(); ++iter ) {
        if ( (*iter)->get_server_id() == ullServerID ) {
            m_oServerList.erase( iter );
            // 同步关闭MsgMgr中实际连接的套接字
            close_server_socket( (*iter)->get_socket_id() );
            LOG_INFO( "Remove server : %lu", ullServerID );
            return ;
        }
    }
    // 理论上不可能执行到这, 打错误日志
    LOG_ERR( "BaseServer exception !, delete server : %lu, MaskSet size : %lu, list : size : %lu", ullServerID, m_oMaskMap.size(), m_oServerList.size() );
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

}
