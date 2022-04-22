/*
    > File Name: Socket.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021-05-06 23:17:48
*/

#ifndef __SOCKET_EDC__
#define __SOCKET_EDC__

#include "exception/EdcBaseException.hpp"
#include "exception/LogException.hpp"
#include "NetworkErrorCode.h"
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <functional>
#include <string>

#if defined( __linux ) || defined ( __linux__ ) || defined( __gnu_linux__ )

#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <unistd.h>

#elif defined( _WIN32 )

#include <winsock2.h>
#include <WS2tcpip.h>
#pragma comment(lib, "ws2_32.lib")

inline int close(SOCKET socket) {
    return ::closesocket( socket );
}

inline int read( SOCKET socket, char* obj, int size ) {
    return recv( socket, obj, size, 0 );
}

inline int write( SOCKET socket, const char* obj, int size ) {
    return send( socket, obj, size, 0 );
}

#define ssize_t int
#define socklen_t int

#endif

namespace Edc {

class Socket {
//Constant
public:
    constexpr static int SOCKET_EMPTY = -1;
//Type
public:
    #if defined( __linux ) || defined ( __linux__ ) || defined( __gnu_linux__ )
        typedef void* pointer;
        typedef const void* const_pointer;
        //Socket通用类型
        typedef int socket_type;
    #elif defined( _WIN32 )
        typedef char* pointer;
        typedef const char* const_pointer;
        typedef SOCKET socket_type;;
        typedef ULONG in_addr_t;
    #endif

//Member Variables
protected:
    //Socket文件描述符
    socket_type m_fd;
    //Socket地址
    sockaddr m_address; 
    //Socket类型
    int m_type;
    
//Static Member Variables
protected:
    static constexpr int DEFAULT_BACKLOG = 32;
    #if defined ( __linux ) || defined ( __linux__ ) || defined( __gnu_linux__ )
        //empty
    #elif defined ( _WIN32 )
        static LPWSADATA m_windowsConf;
    #endif
//Windows socket
public:
    #if defined ( __linux ) || defined ( __linux__ ) || defined( __gnu_linux__ )
        //empty
    #elif defined ( _WIN32 )
        //针对Windows下Socket的特殊处理
        static void _init_windows_socket() {
            if ( m_windowsConf == nullptr ) {
                m_windowsConf = new WSADATA;
                WSAStartup( MAKEWORD(2, 0), m_windowsConf );
            }
        }
        static void _close_windows_socket() {
            WSACleanup();
            delete m_windowsConf;
            m_windowsConf = nullptr;
        }
    #endif
    
//Member Function
public:
    /**
     * @description Socket 初始化套接字
     *
     * @param port 端口 
     * @param ipAddress ip地址 默认为系统指定
     * @param protocol 协议 默认为IPV4
     * @param sockType 套接字类型 默认为Socket流
     * @param bufSize 缓冲区大小
     * @param fd 文件描述符
     */
    Socket() : m_fd( SOCKET_EMPTY ), m_type( SOCKET_EMPTY ) { ::memset( &m_address, 0, sizeof( sockaddr ) ); };
    Socket(const int port, const in_addr_t ipAddress = INADDR_ANY, const int protocol = AF_INET, int sockType = SOCK_STREAM );
    Socket(const char* ipAddress, const int port, const int protocol = AF_INET, int sockType = SOCK_STREAM );
    Socket(const std::string& ipAddress, const int port, const int protocol = AF_INET, int socketType = SOCK_STREAM );
    explicit Socket(const Socket& socket) = delete;
    explicit Socket(Socket&& socket) noexcept;
    Socket( socket_type& fd, sockaddr& address, int sockType = SOCK_STREAM ) noexcept;
    Socket( socket_type& fd, sockaddr* address, int sockType = SOCK_STREAM ) noexcept;
    virtual ~Socket();

    /**
     * @description operator= 转移某个Socket中的对象资源
     *
     * @param socket
     *
     * @return 
     */
    Socket& operator=( Socket&& socket ) noexcept;
    Socket& operator=( Socket& socket ) = delete;
    //绑定IP地址
    void bind();
    //发起一个连接
    void connect();
    //从Socket流中读取数据( 不进行安全检查 )
    ssize_t read( pointer obj, size_t size );
    //从Socket流中读取数据( 进行安全检查 )
    ssize_t read_s( pointer obj, size_t size );
    //向Socket流中写入数据( 不进行安全检查 )
    ssize_t write( const_pointer obj, size_t size );
    //向Socket流中写入数据( 进行安全检查 )
    ssize_t write_s( const_pointer obj, size_t size );
    //从已完成连接队列中返回下一个Socket( 不进行安全检查 )
    Socket accept();
    //从已完成连接队列中返回下一个Socket( 进行安全检查 )
    Socket accept_s();
    //使Socket进入监听状态
    void listen( int backlog = DEFAULT_BACKLOG );
    //关闭Socket
    void close();
    //获取点分10进制格式的IP地址
    std::string get_ipaddress() const ;
    //获取套接字地址数据
    std::pair<int, int> get_address_data() const ;
    // 获取文件描述符
    int get_fd() const noexcept { return m_fd; }
    // 释放文件描述符所有权并返回
    int release_fd() noexcept { int fd = m_fd; m_fd = -1; return fd; }
    // 获取调试信息
    std::string debug_info() const noexcept;
    #if defined ( __linux ) || defined ( __linux__ ) || defined( __gnu_linux__ )

    // 开启TCP的keep alive
    void set_tcp_keep_alive( int keepAilveInterval = 60, int sendInterval = 5, int sendCount = 3, int keepAlive = 1 );
    // 允许地址被复用
    void set_reuse_addr();

    // socket 设置接口
    template<typename T>
    void set_socket_opt( int level, int opt_name, T data ) {
        if ( m_fd == SOCKET_EMPTY ) {
            throw EdcTerminationException( -1, "Set socket opt fail, socket no init" );
        }
        if ( setsockopt( m_fd, level, opt_name, (const void*)&data, sizeof(T) ) ) {
            throw EdcTerminationException( -1, 
                "Set socket opt fail, Socket info : { %s }, opt : { level : %d, optname : %d }, error : %d", 
                debug_info().c_str(), level, opt_name, errno
            );
        }
    }

    #endif

//Static Member Function
public:
    //将主机字节序转换为网络字节序
    static uint16_t encoding( const uint16_t data );
    static uint32_t encoding( const uint32_t data );
    static uint64_t encoding( const uint64_t data );
    static int16_t encoding( const int16_t data );
    static int32_t encoding( const int32_t data );
    static int64_t encoding( const int64_t data );

    //将网络字节序转换为主机字节序
    static uint16_t decoding( const uint16_t data );
    static uint32_t decoding( const uint32_t data );
    static uint64_t decoding( const uint64_t data );
    static int16_t decoding( const int16_t data );
    static int32_t decoding( const int32_t data );
    static int64_t decoding( const int64_t data );

};

inline void Socket::listen( int backlog ) {
    if ( ::listen( m_fd, backlog ) < 0 ) {
        throw EdcTerminationException( NetworkErrorCode::ERROR_BASE_NETWORK, 
           "Listen error,  socket : { %s },  backlog : %d, error code : %d", 
           debug_info().c_str(), backlog, errno );
    }
}

inline ssize_t Socket::read( pointer obj, size_t size ) {
    return ::read( m_fd, obj, size );
}

inline ssize_t Socket::read_s( pointer obj, size_t size ) {
    if ( obj == nullptr ) {
        throw EdcTerminationException( NetworkErrorCode::ERROR_SOCKET_NO_INIT, 
                "Socket not connected!, socket : { %s }", debug_info().c_str() );
    }
    return read( obj, size );
}

inline ssize_t Socket::write( const_pointer obj, size_t size ) {
    ssize_t writeData = 0;
    if ( ( writeData = ::write( m_fd, obj, size ) ) != size ) {
        throw EdcTerminationException(  NetworkErrorCode::ERROR_BASE_NETWORK, 
            "Write error, socket : { %s }, size : %u, write data : %u, error code : %d", 
            debug_info().c_str(), size, writeData, errno );
    }
    return writeData;
}

inline ssize_t Socket::write_s( const_pointer obj, size_t size ) {
    if ( obj == nullptr ) {
        throw EdcTerminationException( NetworkErrorCode::ERROR_SOCKET_NO_INIT, 
                "Socket not connected!, socket : { %s }", debug_info().c_str() );
    }
    ssize_t writeData = 0;
    if ( ( writeData = ::write( m_fd, obj, size ) ) == -1 ) {
        throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
            "Write error, socket : { %s }, size : %u, error code : %d", 
            debug_info().c_str(), size, errno );
    }
    return writeData;
}

inline void Socket::bind() {
    if ( ::bind( m_fd, &m_address, sizeof( m_address ) ) < 0 ) {
        std::string ipAddress = get_ipaddress();
        throw EdcTerminationException( NetworkErrorCode::ERROR_BASE_NETWORK, 
            "Bind error, socket : { %s }, errno : %d", 
            debug_info().c_str(), errno );
    }
}

inline void Socket::connect() {
    if ( ::connect( m_fd, &m_address, sizeof( m_address ) ) < 0 ) {
        std::string ipAddress = get_ipaddress();
        throw EdcTerminationException( NetworkErrorCode::ERROR_BASE_NETWORK, 
            "Connect error, socket : { %s }, errno : %d", 
            debug_info().c_str(), errno );
    }
}

inline Socket Socket::accept() {
    socket_type fd = SOCKET_EMPTY;
    socklen_t addressSize = sizeof( sockaddr );
    sockaddr address;
    if ( ( fd = ::accept( m_fd, &address, &addressSize ) ) == -1 ) {
        std::string ipAddress = get_ipaddress();
        throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
                "Accept error, socket : { %s }, errno : %d", 
                debug_info().c_str(), errno );
    }
    return { fd, address , m_type };
}

inline Socket Socket::accept_s() {
    if ( m_fd == SOCKET_EMPTY ) {
        throw EdcLogException( NetworkErrorCode::ERROR_SOCKET_NO_INIT, 
                "Socket not connected!, socket : { %s }", debug_info().c_str() );
    }
    socket_type fd = SOCKET_EMPTY;
    socklen_t addressSize = sizeof( sockaddr );
    sockaddr address;
    if ( ( fd = ::accept( m_fd, &address, &addressSize ) ) == -1 ) {
        std::string ipAddress = get_ipaddress();
        throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
            "Accept error, socket : { %s }, errno : %d", 
            debug_info().c_str(), errno );
    }
    return { fd, address , m_type };
}

inline Socket& Socket::operator=( Socket&& socket ) noexcept {
    if ( SOCKET_EMPTY != m_fd ) {
        close();
    }
    m_fd = socket.m_fd;
    m_address = socket.m_address;
    m_type = socket.m_type;
    socket.m_fd = -1;
    memset( &socket.m_address, 0, sizeof( sockaddr ) );
    return *this;
}

inline std::string Socket::get_ipaddress() const {
    char dst[INET6_ADDRSTRLEN];
    const sockaddr_in* ipInfo = reinterpret_cast<const sockaddr_in*>( &m_address );
    int size = m_address.sa_family == AF_INET6 ? INET6_ADDRSTRLEN : INET_ADDRSTRLEN;
    if ( ::inet_ntop( m_address.sa_family, &ipInfo->sin_addr, dst, size ) == nullptr )  {
        throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
                "Failed to get the string IP address, errno : %d", errno );
    }
    return dst;
}

inline void Socket::close() {
    if ( ::close( m_fd ) == -1 ) {
        throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
                "Failed to get the string IP address, errno : %d", errno );
    }
    memset( &m_address, 0, sizeof( sockaddr ) );
    m_fd = m_type = -1;
}

inline uint16_t Socket::encoding( uint16_t data ) {
    return htons( data );
}

inline uint32_t Socket::encoding( uint32_t data ) {
    return htonl( data );
}

inline uint64_t Socket::encoding( uint64_t data ) {
    return static_cast<uint64_t>( htonl( ( data << 32 ) >> 32 ) ) << 32 | htonl( data );
}

inline uint16_t Socket::decoding( uint16_t data ) {
    return ntohs( data );
}

inline uint32_t Socket::decoding( uint32_t data ) {
    return ntohl( data );
}

inline uint64_t Socket::decoding( uint64_t data ) {
    return static_cast<uint64_t>( ntohl( ( data << 32 ) >> 32 ) ) << 32 | ntohl( data ) ;
}

inline int16_t Socket::encoding( int16_t data ) {
    return static_cast<int16_t>( encoding( static_cast<uint16_t>( data ) ) );
}

inline int32_t Socket::encoding( int32_t data ) {
    return static_cast<int32_t>( encoding( static_cast<uint32_t>( data ) ) );
}

inline int64_t Socket::encoding( int64_t data ) {
    return static_cast<int64_t>( encoding( static_cast<uint64_t>( data ) ) );
}

inline int16_t Socket::decoding( int16_t data ) {
    return static_cast<int16_t>( decoding( static_cast<uint16_t>( data ) ) );
}

inline int32_t Socket::decoding( int32_t data ) {
    return static_cast<int32_t>( decoding( static_cast<uint32_t>( data ) ) );
}

inline int64_t Socket::decoding( int64_t data ) {
    return static_cast<int64_t>( decoding( static_cast<uint64_t>( data ) ) );
}

#if defined( __linux ) || defined ( __linux__ ) || defined( __gnu_linux__ )
//empty
#elif defined( _WIN32 )

#undef ssize_t
#undef socklen_t

#endif


}
namespace std { 

template<>
class hash<Edc::Socket> {
public:
    uint32_t operator()( const Edc::Socket& obj ) const {
        return obj.get_fd();
    }
};

}

#endif
