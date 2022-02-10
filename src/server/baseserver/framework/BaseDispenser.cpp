/*
    > File Name: BaseDispenser.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月05日 星期三 18时00分05秒
*/

#include "base_message.pb.h"
#include "cs_enum.pb.h"
#include "BaseDispenser.hpp"
#include "BaseActuator.hpp"
#include "SocketExtension.hpp"
#include "exception/EdcBaseException.hpp"
#include "exception/LogException.hpp"
#include "log/LogMgr.hpp"
#include "network/Socket.hpp"
#include "ConfigMgr.hpp"
#include <exception>
#include <google/protobuf/message.h>
#include <memory>
#include <string>
#include <sys/epoll.h>
#include <utility>

namespace Edc {

void BaseDispenser::init() {
    ConfigMgr& stConfMgr = ConfigMgr::instance();
    //默认读取ip与port创建套接字
    const std::string& strIp = stConfMgr.get_value( "ip" );
    int iPort = stConfMgr.get_ivalue( "port" );
    m_oServer = std::move( Socket( strIp, iPort ) );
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
        handle_connect_request( *socket );
    } else  if ( events & EPOLLOUT ){
        // 处理业务请求
        handle_business_request( *socket );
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

//处理业务请求
void BaseDispenser::handle_business_request( Socket& client ) {
    baseproto::DataPkg oCSPkg;
    client >> oCSPkg;
    BaseActuator& oActuator = get_actuator( oCSPkg.head().megid() );
    auto [oCSReq, oCSRes] = oActuator.get_all_entry( oCSPkg.head().megid() );
    oCSReq.Clear(), oCSRes.Clear(); //初始化获取的对象
    oCSReq.ParseFromString( oCSPkg.data() ); //反序列化实体请求
    LOG_DBG( "Handle request : %u, request : %s", 
            oCSPkg.head().megid(), oCSReq.ShortDebugString().c_str() );
    oActuator.handle_message( oCSPkg.head().megid(), oCSReq, oCSRes, client); //处理请求
    LOG_DBG( "Handle request : %u, result : %s", 
            oCSPkg.head().megid(), oCSRes.ShortDebugString().c_str() );
    //构建回包数据 回包由处理函数发送
    //cs::CSHead *pCSHead = oCSPkg.mutable_head();
    //if ( !pCSHead ) {
    //    //理论上不可能执行到这，一旦执行到这，直接终止程序
    //    throw EdcTerminationException( 
    //        "Failed to obtain the protocol header structure, pkg : %s", 
    //        oCSPkg.ShortDebugString().c_str() 
    //    );
    //}
    //pCSHead->set_megid( request_to_result( pCSHead->megid() ) );
    //std::string oReplyData;
    //oCSRes.SerializeToString( &oReplyData ); //序列化回包数据
    //oCSPkg.set_data( std::move( oReplyData ) );
    //client << oCSPkg;
}

//处理新连接请求
void BaseDispenser::handle_connect_request( Socket& socket ) {
    //使用智能指针，确保离开该作用域时一定会释放Socket对象
    std::unique_ptr<Socket> pAutoClient( new Socket( std::move( socket.accept() ) ) );
    m_oEPollMgr.register_event( EPOLLIN | EPOLLET, *pAutoClient );
    //注册到epoll时未发生异常，此时释放智能指针对Socket对象的所有权
    Socket* pClient = pAutoClient.release();
}

//断开某一连接
void BaseDispenser::disconnect( Socket* socket  ) {
    m_oEPollMgr.delete_event( *socket  );
    delete socket;
}


}
