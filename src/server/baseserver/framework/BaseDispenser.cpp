/*
    > File Name: BaseDispenser.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月05日 星期三 18时00分05秒
*/

#include "cs_base_message.pb.h"
#include "cs_enum.pb.h"
#include "BaseDispenser.hpp"
#include "BaseActuator.hpp"
#include "exception/EdcBaseException.hpp"
#include "exception/LogException.hpp"
#include "log/LogMgr.hpp"
#include "network/Socket.hpp"
#include "ConfigMgr.hpp"
#include <exception>
#include <google/protobuf/message.h>
#include <memory>
#include <string>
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

void BaseDispenser::init() {
    ConfigMgr& stConfMgr = ConfigMgr::instance();
    //默认读取ip与port创建套接字
    const std::string& strIp = stConfMgr.get_value( "ip" );
    int iPort = stConfMgr.get_ivalue( "port" );
    m_oServer = std::move( Socket( strIp, iPort ) );
    base_init();
}

void BaseDispenser::base_init() {
    //注册服务器套接字
    m_oEPollMgr.register_event( EPOLLIN | EPOLLET, m_oServer );
}

void BaseDispenser::run() {
    while ( true ) {
        try {
            auto msg = m_oEPollMgr.wait( 10 );
            for ( auto [ events, socket ] : msg ) {
                    handle_epoll( events, socket );
            }
        } catch ( BaseException& e ) {
            LOG_ERR( "Edc error : %s", e.what() );
        } catch ( std::exception& e ) {
            LOG_ERR( "The epoll processing is abnormal : %s", e.what() );
        } 
    }
}

// epoll处理
void BaseDispenser::handle_epoll( int events, Socket* socket ) {
    if ( socket->get_fd() == m_oServer.get_fd() ) {
        //处理新连接请求
        Socket* client = new Socket( m_oServer.accept() );
        if ( is_handle_connect( *client ) )
        {
            //验证通过，epoll将监听新的连接
            m_oEPollMgr.register_event( EPOLLIN | EPOLLET, *client );
            LOG_INFO( "New connection , ip address : %s", client->get_ipaddress().c_str() );
        } else {
            //将指针Socket对象交由智能指针管理，确保离开该作用域时一定会释放Socket对象
            std::unique_ptr<Socket> pAutoClient( client );
            client = nullptr;
            //验证失败，直接断开该连接
            LOG_WAR( "To refuse the request, ip address : %s", client->get_ipaddress().c_str() );
            //处理异常
            notify_client( *pAutoClient, 0, cs::CS_REFUSE_REQUEST_RES ); //告知客户端请求连接被拒绝
        }
        //这里不能再使用client对象
    } else  if ( events & EPOLLOUT ){
        // 处理业务请求
        if ( is_handle_request( *socket ) ) {
            handle_request( *socket ); 
        } else {
            cs::CSPkg oCSPkg;
            *socket >> oCSPkg;
            oCSPkg.clear_data();
            cs::CSHead* pCSHead = oCSPkg.mutable_head();
            if ( !pCSHead ) {
                //分配失败打日志
                LOG_ERR( "Failed to populate the protocol, ip address : %s", socket->get_ipaddress().c_str() );
            } else {
                pCSHead->set_megid( cs::CS_REFUSE_REQUEST_RES ); //设置为拒绝请求标志
            }
            *socket << oCSPkg;
            handle_refuse_request( socket );
        }
    } else {
        LOG_ERR( "Framework exception, socket fd : %d, id address : %s, error no : %d", 
                socket->get_fd(), socket->get_ipaddress().c_str(), errno );
    }
}


//注册执行器
void BaseDispenser::register_actuator( uint32_t uMessageID, BaseActuator& oActuator ) {
    auto stInsertResult = m_oActuatorMap.insert( std::make_pair( uMessageID, &oActuator ) );
    if ( !stInsertResult.second ) {
        throw EdcTerminationException( 
                "The ID is registered, ID : %u, register actuator : %s, used actuator : %s" , 
                uMessageID, oActuator.get_name().c_str(), stInsertResult.first->second->get_name().c_str()
        );
    }
}

//处理请求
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
        oActuator.handle_message( oCSPkg.head().megid(), oCSReq, oCSRes ); //处理请求
        LOG_DBG( "Handle request : %u, result : %s", 
                oCSPkg.head().megid(), oCSRes.ShortDebugString().c_str() );
        //构建回包数据
        cs::CSHead *pCSHead = oCSPkg.mutable_head();
        if ( !pCSHead ) {
            //理论上不可能执行到这，一旦执行到这，直接终止程序
            throw EdcTerminationException( 
                "Failed to obtain the protocol header structure, pkg : %s", 
                oCSPkg.ShortDebugString().c_str() 
            );
        }
        pCSHead->set_megid( request_to_result( pCSHead->megid() ) );
        std::string oReplyData;
        oCSRes.SerializeToString( &oReplyData ); //序列化回包数据
        oCSPkg.set_data( std::move( oReplyData ) );
        client << oCSPkg;
    } catch ( BaseException& e ) {
        e.exec();
    } catch ( std::exception& e ) {
        LOG_ERR( "An error occurred processing the request : %s", e.what() );
    } 
}

void BaseDispenser::notify_client( Socket& oClient, uint32_t uSeqID, uint32_t uMessageID, ::google::protobuf::Message* pRes) {
    cs::CSPkg oCSPkg;
    cs::CSHead *pCSHead = oCSPkg.mutable_head();
    if ( !pCSHead ) {
        throw EdcLogException( "Failed to populate the protocol" );
    }
    pCSHead->set_megid( uMessageID );
    pCSHead->set_seqid( uSeqID );
    if ( pRes ) {
        std::string* pData = oCSPkg.mutable_data();
        pRes->SerializeToString( pData );
    }
    oClient << oCSPkg;
}
    
}
