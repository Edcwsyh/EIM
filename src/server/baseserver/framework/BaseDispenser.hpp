/*
    > File Name: BaseDispenser.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月31日 星期五 10时18分34秒
*/

#ifndef __MESSAGEMGR_EDC__
#define __MESSAGEMGR_EDC__

#include "base/Singleton.hpp"
#include "cs_enum.pb.h"
#include "exception/LogException.hpp"
#include "network/Socket.hpp"
#include "network/EPoll.hpp"
#include "BaseMsgMgr.hpp"
#include "FrameworkErrorCode.h"
#include <google/protobuf/message.h>
#include <unordered_map>

namespace FrameError {

enum DispenserError {
    // 执行器未注册 900000
    ERROR_ACTUATOR_NOT_REGISTER = ErrorCode::ENM_BASE_DISPENSER_START, 
    ERROR_ACTUATOR_ALREADY_REGISTER, // 执行器已注册 900001
};

}

namespace Edc {

class BaseActuator;

class BaseDispenser {
//Type
public:
    
//Constant
public:
    static constexpr uint32_t MAX_MESSAGE_SIZE = 512;
protected:
    
//Member Variables
protected:
    Socket m_oServer;
    EPoll m_oEPollMgr;
    std::unordered_map<uint32_t, BaseActuator*> m_oActuatorMap;
    BaseMsgMgr* m_pMsgMgr;
    
//Static Member Variables
protected:
    
//Member Function
public:
    BaseDispenser() : m_pMsgMgr( &Singleton<BaseMsgMgr>::instance() ) {  };
    virtual ~BaseDispenser() = default;
    BaseDispenser& operator=( BaseDispenser& ) = delete;

    //初始化
    void init();

    // 系统管理器初始化
    virtual void system_manager_init() {  }

    // 执行器初始化( 将被init调用 )
    virtual void actuator_init() {  }

    //运行分发器
    void run();
    //注册执行器
    void register_actuator( uint32_t uMessageID, BaseActuator& oActuator );
    // 设置分发器的内置MsgMgr
    void set_msg_mgr( BaseMsgMgr& oMsgMgr ) { m_pMsgMgr = &oMsgMgr;};
    // 获取内置分发器
    BaseMsgMgr& get_msg_mgr() const noexcept { return *m_pMsgMgr; };
    //获取对应的执行器
    BaseActuator& get_actuator( uint32_t uMessageID );
    // 断开某一连接
    virtual void disconnect( uint64_t ullSocketID );
    // 消息ID转换函数
    //virtual uint32_t request_to_result( uint32_t uMessageID ) { return uMessageID + cs::CS_ENUM_REVISED_VALUE; };
    // epoll处理逻辑
    virtual void handle_epoll( int events, Socket& socket );
    //处理新连接请求
    virtual void handle_connect_request( Socket& socket );
    //处理业务请求
    virtual void handle_business_request( Socket& socket );
    // 注册一个新的Socket到分发器中
    // 返回新的Socket地址
    Socket& register_new_socket( Socket&& socket );


//Static Member Function
public:
    
};

inline BaseActuator& BaseDispenser::get_actuator( uint32_t uMessageID ) {
    auto pTarget = m_oActuatorMap.find( uMessageID );
    if ( m_oActuatorMap.end() == pTarget ||  !pTarget->second ) {
        throw EdcLogException( FrameError::ERROR_ACTUATOR_NOT_REGISTER, 
            "No corresponding actuator was found, meesgae id : %u", uMessageID );
    }
    return *pTarget->second;
}

inline Socket& BaseDispenser::register_new_socket( Socket&& socket ) {
    Socket* pSocket = m_pMsgMgr->add_socket( std::move(socket) );
    if ( !pSocket ) {
        throw EdcLogException( -1, "Failed to add a socket, ip : %s", socket.get_ipaddress().c_str() );
    }
    m_oEPollMgr.register_event( EPOLLIN | EPOLLET, *pSocket );
    return *pSocket;
}

}
#endif
