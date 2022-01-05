/*
    > File Name: BaseDispenser.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月05日 星期三 18时00分05秒
*/

#include "cs_base_message.pb.h"
#include "BaseDispenser.hpp"
#include "BaseActuator.hpp"
#include "exception/EdcBaseException.hpp"
#include "LogMgr.hpp"
#include <google/protobuf/message.h>
#include <memory>
#include <utility>

namespace Edc {
    
Socket& operator>>( Socket& socket, ::google::protobuf::Message& csPkg ) noexcept {
    uint32_t dataSize = 0;
    char buffer[BaseDispenser::MAX_MESSAGE_SIZE];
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

Socket& operator<<( Socket& socket, const ::google::protobuf::Message& csPkg ) noexcept {
    char buffer[BaseDispenser::MAX_MESSAGE_SIZE];
    size_t writeSize = csPkg.ByteSizeLong();
    if ( writeSize >= BaseDispenser::MAX_MESSAGE_SIZE ) {
        LOG_ERR( "Too much data needs to be written, max : %u, write data : %u, message info : %s, ip : %s", 
                BaseDispenser::MAX_MESSAGE_SIZE, writeSize, csPkg.ShortDebugString().c_str(), 
                socket.get_ipaddress().c_str() );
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

void BaseDispenser::run() {
    //注册服务器套接字
    m_oEPollMgr.register_event( EPOLLIN | EPOLLET, m_oServer );
    while ( true ) {
        auto msg = m_oEPollMgr.wait( 10 );
        for ( auto [ events, socket ] : msg ) {
            if ( socket->get_fd() == m_oServer.get_fd() ) {
                //处理新连接请求
                Socket* client = new Socket( m_oServer.accept() );
                m_oEPollMgr.register_event( EPOLLIN | EPOLLET, *client );
                LOG_INFO( "New connection , ip address : %s", client->get_ipaddress().c_str() );
            } else  if ( events & EPOLLOUT ){
                handle_request( *socket );
            } else {
                LOG_ERR( "Framework exception, socket fd : %d, id address : %s, error no : %d", 
                        socket->get_fd(), socket->get_ipaddress().c_str(), errno );
            }
        }
    }
}


//注册接口类，T：接口类型
void BaseDispenser::register_application( uint32_t uMessageID, BaseActuator& m_oActuator ) {
    auto stInsertResult = m_oActuatorMap.insert( std::make_pair( uMessageID, &m_oActuator ) );
    if ( !stInsertResult.second ) {
        throw EdcTerminationException( 
                "The ID is registered, ID : %u, register actuator : %s, used actuator : %s" , 
                uMessageID, m_oActuator.get_name().c_str(), stInsertResult.first->second->get_name().c_str()
        );
    }
}

//读取
void BaseDispenser::handle_request( Socket& client ) noexcept {
    cs::CSPkg oCSPkg;
}
    
}
