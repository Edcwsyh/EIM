/*
    > File Name: Socket.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021-05-08 23:16:44
*/

#include <iostream>
#include "Socket.hpp"

namespace Edc{

#if defined ( __linux ) || defined ( __linux__ ) || defined( __gnu_linux__ )
    //empty
#elif defined ( WIN32 )
    LPWSADATA Socket::m_windowsConf = nullptr;
#endif

#ifndef SOCKET_THROW_EXCEPT
#define SOCKET_THROW_EXCEPT() SocketException::throw_socket( __FILE__, __LINE__ )
#endif
    
Socket::Socket(int port, const in_addr_t ipAddress,  int protocol, int sockType ) {
    memset( &m_address, 0, sizeof( sockaddr ) );
    sockaddr_in *address = ( sockaddr_in* )&m_address;
    address->sin_family = protocol;
    address->sin_addr.s_addr = htonl( ipAddress );
    address->sin_port = htons( port );
    if ( ( m_fd = socket( protocol, sockType, 0 ) ) == -1 ) {
        SOCKET_THROW_EXCEPT();
    }
}

Socket::Socket(const char* ipAddress, int port, int protocol, int sockType )  {
    memset( &m_address, 0, sizeof( sockaddr ) );
    sockaddr_in *address = ( sockaddr_in* )&m_address;
    address->sin_family = protocol;
    switch ( inet_pton( protocol, ipAddress, &address->sin_addr ) )  {
        case -1 : SOCKET_THROW_EXCEPT();break;
        case 0 : SocketException::throw_socket( __FILE__, __LINE__ , "Invalid ip address");break;
        default: break;
    }
    address->sin_port = htons( port );
    if ( ( m_fd = socket( protocol, sockType, 0 ) ) == -1 ) {
        SOCKET_THROW_EXCEPT();
    }
}

Socket::Socket( const std::string& ipAddress, int port, int protocol, int sockType ) {
    memset( &m_address, 0, sizeof( sockaddr ) );
    sockaddr_in *address = ( sockaddr_in* )&m_address;
    address->sin_family = protocol;
    switch ( inet_pton( protocol, ipAddress.c_str(), &address->sin_addr ) )  {
        case -1 : SOCKET_THROW_EXCEPT();break;
        case 0 : SocketException::throw_socket( __FILE__, __LINE__ , "Invalid ip address");break;
        default: break;
    }
    address->sin_port = htons( port );
    if ( ( m_fd = socket( protocol, sockType, 0 ) ) == -1 ) {
        SOCKET_THROW_EXCEPT();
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
        if ( ::close( m_fd ) == -1 ) {
            SOCKET_THROW_EXCEPT();
        }
    }
}

}
