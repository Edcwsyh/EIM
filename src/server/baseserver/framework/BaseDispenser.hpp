/*
    > File Name: BaseDispenser.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月31日 星期五 10时18分34秒
*/

#ifndef __MESSAGEMGR_EDC__
#define __MESSAGEMGR_EDC__

#include "base/Singleton.hpp"
#include "cs_base_message.pb.h"
#include "cs_enum.pb.h"
#include "exception/LogException.hpp"
#include "network/Socket.hpp"
#include "network/EPoll.hpp"
#include <google/protobuf/message.h>
#include <unordered_map>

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
    
//Static Member Variables
protected:
    
//Member Function
public:
    BaseDispenser() = default;
    virtual ~BaseDispenser() = default;
    BaseDispenser& operator=( BaseDispenser& ) = delete;

    //初始化
    virtual void init();

    void base_init();

    //运行分发器
    void run();
    //注册执行器
    void register_actuator( uint32_t uMessageID, BaseActuator& oActuator );
    //获取对应的执行器
    BaseActuator& get_actuator( uint32_t uMessageID );
    //处理请求
    void handle_request( Socket& client ) noexcept;
    // 断开某一连接
    void disconnect( Socket* socket );
    // 通知客户端
    void notify_client( Socket& oClient, uint32_t uSeqID, uint32_t uMessageID, ::google::protobuf::Message* pRes = nullptr );
    // 消息ID转换函数
    virtual uint32_t request_to_result( uint32_t uMessageID ) { return uMessageID + cs::CS_ENUM_REVISED_VALUE; };
    // epoll处理逻辑
    virtual void handle_epoll( int events, Socket* socket );
    // 是否处理新的连接
    virtual bool is_handle_connect( Socket& socket ) const noexcept { return true; }
    // 是否处理请求
    virtual bool is_handle_request( Socket& socket ) const noexcept { return true; }
    // 拒绝请求后的处理逻辑，默认断开客户端的连接
    virtual void handle_refuse_request ( Socket *socket ) {  };


//Static Member Function
public:
    
};

//声明 Socket传输函数
Socket& operator>>( Socket& socket, ::google::protobuf::Message& csPkg );
Socket& operator<<( Socket& socket, const ::google::protobuf::Message& csPkg );

inline void BaseDispenser::disconnect( Socket* socket ) {
    m_oEPollMgr.delete_event( *socket );
    delete socket;
}

inline BaseActuator& BaseDispenser::get_actuator( uint32_t uMessageID ) {
    auto pTarget = m_oActuatorMap.find( uMessageID );
    if ( !pTarget->second ) {
        throw EdcLogException( "No corresponding actuator was found, meesgae id : %u", uMessageID );
    }
    return *pTarget->second;
}

}
#endif
