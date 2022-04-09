/*
    > File Name: GlobalConnect.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月06日 星期三 14时10分13秒
*/

#ifndef __GLOBALCONNECT_EDC__
#define __GLOBALCONNECT_EDC__

#include "base/Singleton.hpp"
#include "ss_server.pb.h"
#include <cstdint>

namespace Service{

class GlobalConnect : public Edc::Singleton<GlobalConnect> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    uint64_t m_ullSocketID;
    
//Static Member Variables
protected:
    
//Member Function
public:
    GlobalConnect();
    explicit GlobalConnect( const GlobalConnect& ) = delete;
    explicit GlobalConnect( GlobalConnect&& ) = delete;
    ~GlobalConnect() = default;
    GlobalConnect& operator=( const GlobalConnect& ) = default;
    GlobalConnect& operator=( GlobalConnect&& ) = delete;

    void init();

    uint64_t get_socket_id() const noexcept { return m_ullSocketID; };

    void connect_to_global();
    void hanle_register_server( const ss::SSRegisterServerRes& oRes );
//Static Member Function
public:
    
};

}

#endif
