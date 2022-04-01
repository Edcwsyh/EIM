/*
    > File Name: GlobalConnect.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Wed Mar 30 13:37:24 2022
*/

#ifndef __GLOBALCONNECT_EDC__
#define __GLOBALCONNECT_EDC__

#include <cstdint>
#include <string>
#include "base/Singleton.hpp"
#include "log/LogMgr.hpp"
#include "ss_server.pb.h"

namespace DB {

class GlobalConnect : public Edc::Singleton<GlobalConnect> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    uint64_t m_ullSocketID;
    std::string m_oPassword;
    
//Static Member Variables
protected:
    
//Member Function
public:
    GlobalConnect();
    explicit GlobalConnect( GlobalConnect& ) = delete;
    explicit GlobalConnect( GlobalConnect&& ) = delete;
    ~GlobalConnect() = default;
    GlobalConnect& operator=( GlobalConnect& ) = default;
    GlobalConnect& operator=( GlobalConnect&& ) = delete;

    void hanlde_register_res( const ss::SSRegisterServerRes& oCSRes );

    void init();
//Static Member Function
public:
    
};

inline void GlobalConnect::hanlde_register_res( const ss::SSRegisterServerRes& oCSRes ) {
    if ( oCSRes.error() ) {
        LOG_ERR( "Failed to register the server, error : %d", oCSRes.error() );
    } else {
        LOG_INFO( "Registering the server succeeded!" );
    }
}

}
#endif
