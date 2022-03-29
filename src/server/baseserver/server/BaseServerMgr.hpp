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
#include <utility>

namespace FrameworkError {

enum BaseServerError {
    // 服务器已注册 904000
    ERROR_SERVER_ALREADY_REGISTER = ErrorCode::ENM_BASE_SERVER_MGR_START, 
    ERROR_SERVER_LIST_EMPTY,    //服务器列表为空 904001
    ERROR_SERVER_NO_REGISTER,   //服务器未注册   904002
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
    std::unordered_map<uint64_t, BaseServer*> m_oMaskMap; //服务器ID集合
    ServerList::iterator m_pIter; //服务器集合迭代器
    std::string m_password; //服务器密码
    
//Static Member Variables
protected:
    
//Member Function
public:
    BaseServerMgr() = default;
    BaseServerMgr( BaseServerMgr& ) = default;
    BaseServerMgr( BaseServerMgr&& ) = default;
    virtual ~BaseServerMgr() = default;
    BaseServerMgr& operator=( BaseServerMgr& ) = default;
    BaseServerMgr& operator=( BaseServerMgr&& ) = default;

    // 初始化
    void init();
    virtual void init_after() {  }

    const std::string& get_server_password() const noexcept { return m_password; }

    // 获取一个空闲的服务器
    virtual BaseServer& get_server() { return get_base_server(); };
    BaseServer& get_base_server();

    //通过ID查找服务器
    virtual BaseServer& get_server_by_id( uint64_t ullServerID ) const { 
        return get_base_server_by_id( ullServerID ); 
    }
    BaseServer& get_base_server_by_id( uint64_t ullServerID ) const;

    // 注册一个服务器
    void register_server( std::unique_ptr<BaseServer> pServer );
    // 从列表中移除某个服务器
    void remove_server( const uint64_t ullServerID ) noexcept;
    // 关闭服务器连接的套接字函数
    virtual void close_server_socket( uint64_t uSocketID ) = 0;
    // 获取debug信息
    virtual std::string debug_info() const noexcept;
    
//Static Member Function
public:
    
};

inline void BaseServerMgr::register_server( std::unique_ptr<BaseServer> pServer ) {
    if ( nullptr == pServer ) {
        throw EdcLogException( -1, "Pointer is null!" );
    }
    auto oRes = m_oMaskMap.insert( std::make_pair( pServer->get_server_id(), pServer.get() ) );
    if ( !oRes.second ) {
        throw EdcLogException( 
            FrameworkError::ERROR_SERVER_ALREADY_REGISTER, 
            "The server is registered, server id : %lu, old server type :%u", 
            pServer->get_server_id(), pServer->get_server_type()
        );
    }
    m_oServerList.push_back( std::move( pServer ) );
}

inline BaseServer& BaseServerMgr::get_base_server_by_id( uint64_t ullServerID ) const {
    auto oTarget = m_oMaskMap.find( ullServerID );
    if ( m_oMaskMap.end() == oTarget ) {
        throw EdcLogException( 
            FrameworkError::ERROR_SERVER_NO_REGISTER, 
            "The server is not registered, service id : %lu", ullServerID
        );
    }
    return *oTarget->second;
}

}

#endif
