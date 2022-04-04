/*
    > File Name: GlobalServerMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月14日 星期一 10时02分45秒
*/

#ifndef __GLOBALSERVERMGR_EDC__
#define __GLOBALSERVERMGR_EDC__

#include "BaseServerMgr.hpp"
#include "base/Singleton.hpp"
#include "GlobalServer.hpp"

namespace EIM{

class GlobalServerMgr : public Edc::BaseServerMgr, public Edc::Singleton<GlobalServerMgr> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    
//Static Member Variables
protected:
    
//Member Function
public:
    GlobalServerMgr() = default;
    GlobalServerMgr( GlobalServerMgr& ) = delete;
    GlobalServerMgr( GlobalServerMgr&& ) = delete;
    virtual ~GlobalServerMgr() = default;
    GlobalServerMgr& operator=( GlobalServerMgr& ) = default;
    GlobalServerMgr& operator=( GlobalServerMgr&& ) = delete;

    virtual GlobalServer& get_server();
    virtual GlobalServer* get_server_by_id( uint64_t ullServerID ) const;
    virtual void close_server_socket( uint64_t uSocketID );
//Static Member Function
public:
    
};

}
#endif
