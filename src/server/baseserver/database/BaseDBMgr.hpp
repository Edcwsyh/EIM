/*
    > File Name: BaseDBMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月19日 星期六 13时02分22秒
*/

#ifndef __BASEDBMGR_EDC__
#define __BASEDBMGR_EDC__

#include "BaseUser.hpp"
#include "base/Singleton.hpp"
#include "ss_database.pb.h"
#include <vector>
#include <memory>
#include <functional>

namespace Edc{

class BaseDBMgr{
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    uint64_t m_ullSocketID; //Database socketID
    
//Static Member Variables
protected:
    
//Member Function
public:
    BaseDBMgr() = default;
    explicit BaseDBMgr( const BaseDBMgr& ) = delete;
    explicit BaseDBMgr( BaseDBMgr&& ) = delete;
    ~BaseDBMgr() = default;
    BaseDBMgr& operator=( const BaseDBMgr& ) = default;
    BaseDBMgr& operator=( BaseDBMgr&& ) = delete;

    inline uint64_t get_socket_id() const noexcept { return m_ullSocketID; };
    //inline void set_socket_id( uint64_t ullSocketID ) { m_ullSocketID = ullSocketID; };

    // 注册数据库服务器
    void register_database( uint64_t ullSocketID );

    virtual void init_data_from_database() = 0;

    // 获取二进制IP地址
    inline uint32_t get_ip() const noexcept { return m_ullSocketID >> 32; }

//Static Member Function
public:
    
};

}
#endif
