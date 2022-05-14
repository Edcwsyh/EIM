/*
    > File Name: GlobalServerMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月14日 星期一 10时02分45秒
*/

#ifndef __GLOBALSERVERMGR_EDC__
#define __GLOBALSERVERMGR_EDC__

#include "BaseServer.hpp"
#include "BaseServerMgr.hpp"
#include "base/Singleton.hpp"
#include "GlobalServer.hpp"
#include <algorithm>
#include <list>
#include <memory>

namespace EIM{

class GlobalServerMgr : public Edc::BaseServerMgr, public Edc::Singleton<GlobalServerMgr> {
//Type
public:
    typedef std::list<std::unique_ptr<Edc::BaseServer>>::iterator ListNode;
    
//Constant
public:
protected:
    
//Member Variables
protected:
    std::unique_ptr<GlobalServer> m_pDatabase;
    
//Static Member Variables
protected:
    
//Member Function
public:
    GlobalServerMgr() = default;
    GlobalServerMgr( GlobalServerMgr& ) = delete;
    GlobalServerMgr( GlobalServerMgr&& ) = delete;
    virtual ~GlobalServerMgr() = default;
    GlobalServerMgr& operator=( GlobalServerMgr& ) = delete;
    GlobalServerMgr& operator=( GlobalServerMgr&& ) = delete;

    virtual GlobalServer& get_server();
    virtual GlobalServer* get_server_by_id( uint64_t ullServerID ) const;
    virtual void close_server_socket( uint64_t uSocketID );

    void event_user_login( Edc::BaseServer& oServer ); //用户登录事件
    void event_user_logout( Edc::BaseServer& oServer ); //用户登出事件

    void register_database( std::unique_ptr<GlobalServer> pDatabase );

private:
    void base_event_user_login( ListNode& oNode ); //登录模块的基础事件处理
//Static Member Function
public:
    
};

}
#endif
