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
    uint32_t m_uServicePort; //服务器的服务端口
    uint64_t m_ullWeight; //当前服务器的权重
    uint32_t m_uIndex; //服务器在列表中的索引值
    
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
    void set_service_port( uint32_t uServicePort ) noexcept { m_uServicePort = uServicePort; };
    void set_index( uint32_t uIndex ) noexcept { m_uIndex = uIndex; };
    //getter
    uint64_t get_server_id() const noexcept { return m_ullSocketID; };
    uint64_t get_socket_id() const noexcept { return m_ullSocketID; };
    uint32_t get_server_type() const noexcept { return m_uServerType; };
    uint32_t get_service_port() const noexcept { return m_uServicePort; };
    uint32_t get_bin_ip() const noexcept { return m_ullSocketID >> 32; }; //获取二进制IP地址
    uint32_t get_index() const noexcept { return m_uIndex; };

    void weight_increase( int64_t illValue ) noexcept { m_ullWeight += illValue; } //增加服务器权重

    uint64_t get_weight() const noexcept { return m_ullWeight; } //获取服务器权重


//Static Member Function
public:
    
};

}
#endif
