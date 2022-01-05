/*
    > File Name: MessageMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月21日 星期二 14时25分06秒
*/

#include "MessageMgr.hpp"
#include "ConfigMgr.hpp"
#include "Socket.hpp"
#include "BaseApp.hpp"
#include "exception/EdcBaseException.hpp"
#include "cs_base_message.pb.h"
#include "LogMgr.hpp"
#include <cerrno>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <functional>
#include <google/protobuf/message.h>
#include <memory>
#include <sys/epoll.h>
#include <utility>

namespace Edc {

Socket& operator>>( Socket& socket, cs::CSPkg& csPkg ) noexcept {
    uint32_t dataSize = 0;
    char buffer[MessageMgr::MAX_MESSAGE_SIZE];
    try {
        ssize_t readSize = socket.read( &dataSize, sizeof( uint32_t ) );
        //前4字节记录该消息的总长度
        //读取消息结构
        readSize = socket.read( buffer, dataSize );
        csPkg.ParseFromArray( buffer, readSize ); //反序列化
    } catch ( std::exception& error ) {
        LOG_ERR( "%s", error.what() );
    }
    return socket;
}

Socket& operator<<( Socket& socket, const cs::CSPkg& csPkg ) noexcept {
    char buffer[MessageMgr::MAX_MESSAGE_SIZE];
    size_t writeSize = csPkg.ByteSizeLong();
    if ( writeSize >= MessageMgr::MAX_MESSAGE_SIZE ) {
        LOG_ERR( "Too much data needs to be written, max : %u, write data : %u, message id : %u, ip : %s", 
                MessageMgr::MAX_MESSAGE_SIZE, writeSize, csPkg.head().megid(), socket.get_ipaddress().c_str() );
        return socket;
    }
    csPkg.SerializeToArray( buffer, writeSize ); //序列化
    try {
        socket.write( buffer,writeSize ); //发送数据
    } catch ( std::exception& error ) {
        LOG_ERR( "%s", error.what() );
    }
    return socket;
}

void MessageMgr::init() {
    int port = ConfigMgr::instance().get_ivalue( "port" ); //端口
    uint32_t coreNum = ConfigMgr::instance().get_uvalue( "core" ); //线程数
    m_socket = std::move( Socket( port ) );
    m_socket.bind();
    m_socket.listen();
    m_threadPool.start( coreNum ); //运行线程池
    LOG_INFO( "MessageMgr init success" );
}

template<typename T>
void MessageMgr::Register( uint32_t messageID, BaseMsgApp* messageApp ) {
    if ( auto finder = m_appMap.find( messageID ); m_appMap.end() != finder ) {
        throw EdcTerminationException( "EIM::framework", "Message registered, message id : %u", messageID );
    }
    auto result = m_appMap.insert( std::make_pair( messageID, std::make_pair( messageApp, new T ) ) );
    if ( !result.second )
    {
        throw EdcTerminationException( "EIM::framework", 
                "Message registration failure, message id : %u", messageID );
    }
    LOG_INFO("Registration message : %u", messageID );
}

void MessageMgr::run() {
    //注册服务器套接字
    m_epollMgr.register_event( EPOLLIN | EPOLLET, m_socket );
    while ( true ) {
        auto msg = m_epollMgr.wait( 10 );
        for ( auto [ events, socket ] : msg ) {
            if ( socket->get_fd() == m_socket.get_fd() ) {
                //处理新连接请求
                Socket* client = new Socket( m_socket.accept() );
                m_epollMgr.register_event( EPOLLIN | EPOLLET, *client );
                LOG_INFO( "New connection , ip address : %s", client->get_ipaddress().c_str() );
            } else  if ( events & EPOLLOUT ){
                cs::CSPkg csPkg;
                *socket >> csPkg;
                //提交处理函数
                m_threadPool.submit( m_socket.get_fd(), std::mem_fn(&MessageMgr::handle_request), this, 
                        std::move( csPkg ) );
            } else {
                LOG_ERR( "Framework exception, socket fd : %d, id address : %s, error no : %d", 
                        m_socket.get_fd(), m_socket.get_ipaddress().c_str(), errno );
            }
        }
    }
}

//处理请求
void MessageMgr::handle_request( const cs::CSPkg& csPkg ) const noexcept {
    const cs::CSHead& csHead = csPkg.head();
    //找到对应的消息分发器
    if ( auto target = m_appMap.find( csHead.megid() ); m_appMap.end() == target ) {
        LOG_ERR( "The message distributor was not found, message id : %u", csHead.megid() );
        return ;
    } else {
        BaseApp& application = *target->second;
        std::shared_ptr<::google::protobuf::Message> pCSBody( application.make( csHead.megid() ) );
        if ( nullptr == pCSBody ) {
            LOG_ERR( "Failed to build the message structure, message id : %u", csHead.megid() );
            return ;
        }
        //解包得到数据
        pCSBody->ParseFromString( csPkg.data() );
    }
}

cs::CSPkg MessageMgr::unpack( Socket& socket ) {
    cs::CSPkg csPkg;
    return csPkg;
}

}
