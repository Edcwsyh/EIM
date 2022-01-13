/*
    > File Name: BaseDispenser.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月05日 星期三 18时00分05秒
*/

#include "cs_base_message.pb.h"
#include "BaseDispenser.hpp"
#include "BaseActuator.hpp"
#include "exception/LogException.hpp"
#include "log/LogMgr.hpp"
#include <google/protobuf/message.h>
#include <google/protobuf/stubs/logging.h>
#include <memory>
#include <utility>

namespace Edc {
    
Socket& operator>>( Socket& socket, ::google::protobuf::Message& csPkg ) {
    uint32_t dataSize = 0;
    char buffer[BaseDispenser::MAX_MESSAGE_SIZE];
    ssize_t readSize = socket.read( &dataSize, sizeof( uint32_t ) );
    //前4字节记录该消息的总长度
    //读取消息结构
    readSize = socket.read( buffer, dataSize );
    csPkg.ParseFromArray( buffer, readSize ); //反序列化
    return socket;
}

Socket& operator<<( Socket& socket, const ::google::protobuf::Message& csPkg ) {
    char buffer[BaseDispenser::MAX_MESSAGE_SIZE];
    size_t writeSize = csPkg.ByteSizeLong();
    if ( writeSize >= BaseDispenser::MAX_MESSAGE_SIZE ) {
        throw EdcLogException( 
                "Too much data needs to be written, max : %u, write data : %u, message info : %s, ip : %s", 
                BaseDispenser::MAX_MESSAGE_SIZE, writeSize, csPkg.ShortDebugString().c_str(), 
                socket.get_ipaddress().c_str() );
    }
    csPkg.SerializeToArray( buffer, writeSize ); //序列化
    socket.write( buffer,writeSize ); //发送数据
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


//注册执行器
void BaseDispenser::register_actuator( uint32_t uMessageID, BaseActuator& m_oActuator ) {
    auto stInsertResult = m_oActuatorMap.insert( std::make_pair( uMessageID, &m_oActuator ) );
    if ( !stInsertResult.second ) {
        throw EdcTerminationException( 
                "The ID is registered, ID : %u, register actuator : %s, used actuator : %s" , 
                uMessageID, m_oActuator.get_name().c_str(), stInsertResult.first->second->get_name().c_str()
        );
    }
}

void BaseDispenser::handle_request( Socket& client ) noexcept {
    cs::CSPkg oCSPkg;
    try {
        client >> oCSPkg;
        BaseActuator& oActuator = get_actuator( oCSPkg.head().megid() );
        auto [oCSReq, oCSRes] = oActuator.get_all_entry( oCSPkg.head().megid() );
        oCSReq.Clear(), oCSRes.Clear(); //初始化获取的对象
        oCSReq.ParseFromString( oCSPkg.data() ); //反序列化实体请求
        LOG_DBG( "Handle request : %u, request : %s", 
                oCSPkg.head().megid(), oCSReq.ShortDebugString().c_str() );
        oActuator.handle_message( oCSReq, oCSRes );
        LOG_DBG( "Handle request : %u, result : %s", 
                oCSPkg.head().megid(), oCSRes.ShortDebugString().c_str() );
        //TODO 回包
        cs::CSHead *pCSHead = oCSPkg.mutable_head();
        if ( !pCSHead ) {
            throw EdcLogException( 
                "Failed to obtain the protocol header structure, pkg : %s", 
                oCSPkg.ShortDebugString().c_str() 
            )
        }
    } catch
}
    
}
