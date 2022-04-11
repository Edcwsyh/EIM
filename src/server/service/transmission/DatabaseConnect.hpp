/*
    > File Name: DatabaseConnect.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月06日 星期三 14时14分56秒
*/

#ifndef __DATABASECONNECT_EDC__
#define __DATABASECONNECT_EDC__

#include "base/Singleton.hpp"
#include <cstdint>

namespace Service {

class DatabaseConnect : public Edc::Singleton<DatabaseConnect> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    uint32_t m_uIpData;
    uint32_t m_uPortData;
    
//Static Member Variables
protected:
    
//Member Function
public:
    DatabaseConnect() = default;
    ~DatabaseConnect() = default;
    DatabaseConnect& operator=( const DatabaseConnect& ) = default;

    void set_database_address( uint32_t uIpdata, uint32_t uPortData ) { m_uIpData = uIpdata, m_uPortData = uPortData; };

    void connect_to_database();
    uint64_t get_socket_id() const noexcept {
        return ( ( uint64_t )m_uIpData << 32 | m_uPortData );
    }
//Static Member Function
public:
    
};

}

#endif
