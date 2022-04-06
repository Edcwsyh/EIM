/*
    > File Name: BaseServer.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月12日 星期六 14时49分08秒
*/

#ifndef __BASESERVER_EDC__
#define __BASESERVER_EDC__

#include <cstdint>
#include <string>

namespace Edc {

class BaseServer {
//Type
public:
    enum ServerType {
        ENM_SERVER_SERVICE = 2000,  //Service服务
        ENM_SERVER_GLOBAL,          //Global 服务 
        ENM_SERVER_DATABASE,        //Database 服务
    };
    
//Constant
public:
protected:
    
//Member Variables
protected:
    //uint64_t ullServerID; //服务器ID
    //服务器的ID便是套接字ID
    uint64_t m_ullSocketID; //套接字ID
    uint32_t m_uServerType; //服务器类型
    
//Static Member Variables
protected:
    
//Member Function
public:
    BaseServer() = default;
    explicit BaseServer( const BaseServer& ) = default;
    explicit BaseServer( BaseServer&& ) = default;
    virtual ~BaseServer() = default;
    BaseServer& operator=( const BaseServer& ) = default;
    BaseServer& operator=( BaseServer&& ) = default;

    virtual std::string debug_info() const;

    //setter 
    void set_server_id( uint64_t ullSocketID ) noexcept { m_ullSocketID = ullSocketID; };
    void set_socket_id( uint64_t ullSocketID ) noexcept { m_ullSocketID = ullSocketID; };
    void set_server_type( uint32_t uServerType ) noexcept { m_uServerType = uServerType; };
    //getter
    uint64_t get_server_id() const noexcept { return m_ullSocketID; };
    uint64_t get_socket_id() const noexcept { return m_ullSocketID; };
    uint32_t get_server_type() const noexcept { return m_uServerType; };

//Static Member Function
public:
    
};

}
#endif
