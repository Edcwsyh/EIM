/*
    > File Name: BaseServerMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月12日 星期六 14时59分23秒
*/

#ifndef __BASESERVERMGR_EDC__
#define __BASESERVERMGR_EDC__

#include "BaseServer.hpp"
#include <memory>
#include <list>
#include <sys/types.h>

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

    //获取某个服务器的Key值
    virtual uint64_t get_server_key( BaseServer& oServer ) noexcept { return oServer.get_server_id(); };
    // 获取一个空闲的服务器
    virtual BaseServer& get_server();
    // 注册一个服务器
    void register_server( BaseServer& oServer );
    
//Static Member Function
public:
    
};

}

inline void register_t
#endif
