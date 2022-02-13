/*
    > File Name: BaseServerMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月12日 星期六 14时59分23秒
*/

#ifndef __BASESERVERMGR_EDC__
#define __BASESERVERMGR_EDC__

#include "BaseServer.hpp"
#include "FrameworkErrorCode.h"
#include "exception/LogException.hpp"
#include <memory>
#include <list>
#include <sys/types.h>
#include <unordered_set>

namespace FrameworkError {

enum BaseServerError {
    // 服务器已注册 904000
    ERROR_SERVER_ALREADY_REGISTER = ErrorCode::ENM_BASE_SERVER_MGR_START, 
    ERROR_SERVER_LIST_EMPTY,    //服务器列表为空 904001
};

}

namespace Edc {

class BaseServerMgr {
//Type
public:
    typedef std::list<std::unique_ptr<BaseServer>> ServerList;

    
//Constant
public:
protected:
    
//Member Variables
protected:
    ServerList m_oServerList; //服务器集合
    std::unordered_set<uint64_t> m_oMaskSet; //服务器ID集合
    ServerList::iterator m_pIter; //服务器集合迭代器
    
//Static Member Variables
protected:
    
//Member Function
public:
    BaseServerMgr() = default;
    BaseServerMgr( BaseServerMgr& ) = default;
    BaseServerMgr( BaseServerMgr&& ) = default;
    ~BaseServerMgr() = default;
    BaseServerMgr& operator=( BaseServerMgr& ) = default;
    BaseServerMgr& operator=( BaseServerMgr&& ) = default;

    // 获取一个空闲的服务器
    virtual BaseServer& get_server();
    // 注册一个服务器
    void register_server( std::unique_ptr<BaseServer> pServer );
    // 从列表中移除某个服务器
    void remove_server( const uint64_t ullServerID ) noexcept;
    // 关闭服务器连接的套接字函数
    virtual void close_server_socket( uint64_t uServerID ) = 0;
    // 获取debug信息
    virtual std::string debug_info() const noexcept;
    
//Static Member Function
public:
    
};

inline void BaseServerMgr::register_server( std::unique_ptr<BaseServer> pServer ) {
    if ( nullptr == pServer ) {
        throw EdcLogException( -1, "Pointer is null!" );
    }
    auto oRes = m_oMaskSet.insert( pServer->get_server_id() );
    if ( !oRes.second ) {
        throw EdcLogException( 
            FrameworkError::ERROR_SERVER_ALREADY_REGISTER, 
            "The server is registered, server id : %lu, old server type :%u", 
            pServer->get_server_id(), pServer->get_server_type()
        );
    }
    m_oServerList.push_back( std::move( pServer ) );
}

}

#endif
