/*
    > File Name: BaseDispenser.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月05日 星期三 18时00分05秒
*/

#include "BaseMsgMgr.hpp"
#include "FrameworkMgr.hpp"
#include "base/Singleton.hpp"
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
    int iPort = stConfMgr.get_ivalue( "port" );
    m_oServer = std::move( Socket( iPort ) );
    m_oServer.set_reuse_addr(); //允许地址被复用
    m_oServer.bind();
    m_oServer.listen();
    m_oEPollMgr.register_event( EPOLLIN | EPOLLET, m_oServer );
    LOG_INFO( "Init server socket : { ip : %s, port : (%d)%d }", 
        m_oServer.get_ipaddress().c_str(), iPort,  m_oServer.get_address_data().second )

    //先初始化系统管理器
    system_manager_init();
    //执行器初始化
    actuator_init();
}

void BaseDispenser::run() {
    while ( true ) {
        try {
            auto msg = m_oEPollMgr.wait( 10 );
            for ( auto [ events, socket ] : msg ) {
                handle_epoll( events, *socket );
            }
        } catch ( BaseException& e ) {
            e.exec();
        } catch ( std::exception& e ) {
            LOG_ERR( "The epoll processing is abnormal : %s", e.what() );
        } 
    }
}

// epoll处理
void BaseDispenser::handle_epoll( int events, Socket& socket ) {
    LOG_INFO( "Epoll events : %d, socket : { %s }", events, socket.debug_info().c_str() );
    if ( socket.get_fd() == m_oServer.get_fd() ) {
        // 处理新的连接请求
        handle_connect_request( socket );
    } else if ( events & EPOLLRDHUP || events & EPOLLHUP ) {
        // 对端关闭套接字
        disconnect( socket ); // !注 : 此行代码之后再使用socket对象会导致宕机!
    } else  if ( events & EPOLLIN ){
        // 处理业务请求
        handle_business_request( socket );
    } else {
        LOG_ERR( "Framework exception, socket info :{ %s }, error no : %d, event : %d", 
                socket.debug_info().c_str(), errno, events );
    }
}

//注册执行器
void BaseDispenser::register_actuator( uint32_t uMessageID, BaseActuator& oActuator ) {
    auto stInsertResult = m_oActuatorMap.insert( std::make_pair( uMessageID, &oActuator ) );
    if ( !stInsertResult.second ) {
        throw EdcTerminationException( FrameError::ERROR_ACTUATOR_ALREADY_REGISTER, 
                "The ID is registered, ID : %u, register actuator : %s, used actuator : %s" , 
                uMessageID, oActuator.get_name().c_str(), stInsertResult.first->second->get_name().c_str()
        );
    }
}

//处理业务请求
void BaseDispenser::handle_business_request( Socket& client ) {
    baseproto::DataPkg oCSPkg;
    client >> oCSPkg;
    LOG_DBG( "Received message : { %s }", oCSPkg.ShortDebugString().c_str() );
    // 根据消息找到对应分发器
    BaseActuator& oActuator = get_actuator( oCSPkg.head().megid() );
    // 获取对应的请求实体
    ::google::protobuf::Message& oCSReq = oActuator.get_request_entry( oCSPkg.head().megid() );
    // 将二进制数据反序列化到请求实体中
    oCSReq.ParseFromString( oCSPkg.data() );
    // 处理请求
    oActuator.handle_message( oCSPkg.head(), oCSReq, client);
    //构建回包数据 
    //TODO 有些请求不会立即发送回包数据, 因此回包数据改为由处理函数发送
    //TODO Update Time : 2022年04月15日 星期五 17时56分30秒 :
    //     可以给handle_message增加返回值, 通过返回值决定是否进行回包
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
    Socket& oSocket = register_new_socket( socket.accept() );
    LOG_INFO( "Handling new connections : ip : %s, port : %u, socket id : %lu", 
            oSocket.get_ipaddress().c_str(), oSocket.get_address_data().second, 
            FrameworkMgr::instance().get_msg_mgr().get_socket_id( oSocket ) );
}

//断开某一连接
void BaseDispenser::disconnect_socketid( uint64_t ullSocketID  ) {
    //先从epoll中移除
    Socket* pSocket = FrameworkMgr::instance().get_msg_mgr().get_socket_by_id( ullSocketID );
    if ( !pSocket ) {
        LOG_ERR( "The Socket object was not found, socket id : %lu", ullSocketID );
        return;
    }
    disconnect( *pSocket );
}

void BaseDispenser::disconnect( Socket& oSocket ) {
    LOG_DBG( "Disconnects actively : socket info : %s", oSocket.debug_info().c_str() );
    m_oEPollMgr.delete_event( oSocket  );
    //从消息管理器中移除
    FrameworkMgr::instance().get_msg_mgr().disconnect_socket( oSocket );
}


}
