/*
    > File Name: Socket.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021-05-08 23:16:44
*/

#include <asm-generic/socket.h>
#include <cerrno>
#include <cstdio>
#include <iostream>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <netdb.h>
#include <utility>
#include "exception/EdcBaseException.hpp"
#include "exception/LogException.hpp"
#include "Socket.hpp"

namespace Edc{

#if defined ( __linux ) || defined ( __linux__ ) || defined( __gnu_linux__ )
    //empty
#elif defined ( WIN32 )
    LPWSADATA Socket::m_windowsConf = nullptr;
#endif
    
Socket::Socket(int port, const in_addr_t ipAddress,  int protocol, int sockType ) 
    : m_fd(-1), m_type( sockType ) 
{
    memset( &m_address, 0, sizeof( sockaddr ) );
    sockaddr_in *address = ( sockaddr_in* )&m_address;
    address->sin_family = protocol;
    address->sin_addr.s_addr = htonl( ipAddress );
    address->sin_port = htons( port );
    if ( ( m_fd = socket( protocol, sockType, 0 ) ) == -1 ) {
        throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
            "Error creating socket, protocol : %d, socket type : %d, errno : %d", 
            protocol, sockType, errno );
    }
}

Socket::Socket(const char* ipAddress, int port, int protocol, int sockType )  
    : m_fd(-1), m_type( sockType ) 
{
    memset( &m_address, 0, sizeof( sockaddr ) );
    sockaddr_in *address = ( sockaddr_in* )&m_address;
    address->sin_family = protocol;
    switch ( inet_pton( protocol, ipAddress, &address->sin_addr ) )  {
        case -1 : 
            throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
                "The IP address translation failed, errno : %d", errno );
            break;
        case 0 :  
            throw EdcLogException( NetworkErrorCode::ERROR_INVALID_IP, 
                "The IP address is invalid, socket : { %s }", debug_info().c_str() );
            break;
        default: break;
    }
    address->sin_port = htons( port );
    if ( ( m_fd = socket( protocol, sockType, 0 ) ) == -1 ) {
        throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
            "Error creating socket, protocol : %d, socket type : %d, errno : %d", 
            protocol, sockType, errno );
    }
}

Socket::Socket( const std::string& ipAddress, int port, int protocol, int sockType ) 
    : m_fd(-1), m_type( sockType ) 
{
    memset( &m_address, 0, sizeof( sockaddr ) );
    sockaddr_in *address = ( sockaddr_in* )&m_address;
    address->sin_family = protocol;
    switch ( inet_pton( protocol, ipAddress.c_str(), &address->sin_addr ) )  {
        case -1 : 
            throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
                "The IP address translation failed, errno : %d", errno );
            break;
        case 0  :  
            throw EdcLogException( NetworkErrorCode::ERROR_INVALID_IP, 
                    "The IP address is invalid, ip socket : { %s }", debug_info().c_str() );
            break;
        default: break;
    }
    address->sin_port = htons( port );
    if ( ( m_fd = socket( protocol, sockType, 0 ) ) == -1 ) {
        throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
            "Error creating socket, protocol : %d, socket type : %d, errno : %d", 
            protocol, sockType, errno );
    }
}

//Socket::Socket( const Socket& socket ) noexcept {
//    m_fd = socket.m_fd;
//    m_address = socket.m_address;
//    m_type = socket.m_type;
//}

Socket::Socket( Socket&& socket ) noexcept {
    m_fd = socket.m_fd;
    m_address = socket.m_address;
    m_type = socket.m_type;
    socket.m_fd = -1;
    socket.m_type = -1;
    memset( &socket.m_address, 0, sizeof( sockaddr ) );
}

Socket::Socket( socket_type& fd, sockaddr& address, int socketType ) noexcept {
    m_fd = fd;
    m_address = address;
    m_type = socketType;
    fd = -1;
    memset( &address, 0, sizeof( sockaddr ) );
}

Socket::Socket( socket_type& fd, sockaddr* address, int socketType) noexcept {
    m_fd = fd;
    m_address = *address;
    m_type = socketType;
    fd = -1;
    memset( address, 0, sizeof( sockaddr ) );
}

Socket::~Socket() {
    if ( m_fd != -1 ) {
        close();
    }
}

std::pair<int, int> Socket::get_address_data() const {
    switch( m_address.sa_family ) {
        case AF_INET : 
        {
            const sockaddr_in* ipInfo = reinterpret_cast<const sockaddr_in*>( &m_address );
            return std::make_pair( decoding(ipInfo->sin_addr.s_addr), decoding( ipInfo->sin_port ) );
        }
        case AF_INET6 :
        {
            const sockaddr_in6* ipInfo = reinterpret_cast<const sockaddr_in6*>( &m_address );
            return std::make_pair( 0, decoding(ipInfo->sin6_port) ); //TODO IPV6为128字节，暂时不反回地址数据，后续优化
        }
        default:
        {
            throw EdcLogException( NetworkErrorCode::ERROR_UNKNOW_SOCKET_FAMILY, 
                    "Unknown socket type, family : %d", m_address.sa_family );
        }
    }
    return std::make_pair( -1, -1 ); //不可能执行到这
}


std::string Socket::debug_info() const noexcept {
    char buffer[BUFSIZ];
    snprintf( buffer, BUFSIZ, "fd : %d, ip : %s, port : %u", 
        m_fd, get_ipaddress().c_str(), get_address_data().second );
    return buffer;
}

#if defined ( __linux ) || defined ( __linux__ ) || defined( __gnu_linux__ )

void Socket::set_tcp_keep_alive( int keepAilveInterval, int sendInterval, int sendCount, int keepAlive ) 
{
    // 设置Keep alive属性
    set_socket_opt( SOL_SOCKET, SO_KEEPALIVE, keepAlive );
    // 设置检测间隔
    set_socket_opt( SOL_TCP, TCP_KEEPIDLE, keepAilveInterval );
    // 设置检测重发时间
    set_socket_opt( SOL_TCP, TCP_KEEPINTVL, sendInterval );
    // 设置重发次数
    set_socket_opt( SOL_TCP, TCP_KEEPCNT, sendCount );
}

void Socket::set_reuse_addr() {
    set_socket_opt( SOL_SOCKET, SO_REUSEADDR, 1 );
}


#endif

}
