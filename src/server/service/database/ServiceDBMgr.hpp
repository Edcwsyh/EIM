/*
    > File Name: ServiceDBMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月11日 星期一 14时36分38秒
*/

#ifndef __SERVICEDBMGR_EDC__
#define __SERVICEDBMGR_EDC__

#include "database/BaseDBMgr.hpp"
#include "base/Singleton.hpp"
#include "ss_database.pb.h"

namespace Service {

class User;

class ServiceDBMgr : public Edc::Singleton<ServiceDBMgr> {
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
    ServiceDBMgr() = default;
    ~ServiceDBMgr() = default;
    ServiceDBMgr& operator=( const ServiceDBMgr& ) = default;

    void init();

    void save_user( const User& oUser );

    void handle_save_user_res( const ss::SSUpdateUserRes& oRes );
//Static Member Function
public:
    
};

}

#endif
