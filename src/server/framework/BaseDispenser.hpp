/*
    > File Name: BaseDispenser.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月31日 星期五 10时18分34秒
*/

#ifndef __MESSAGEMGR_EDC__
#define __MESSAGEMGR_EDC__

#include "base/Singleton.hpp"
#include "network/Socket.hpp"
#include "network/EPoll.hpp"
#include <google/protobuf/message.h>
#include <unordered_map>

namespace Edc {

class BaseActuator;

class BaseDispenser : public Singleton<BaseDispenser> {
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
    ~BaseDispenser() = default;
    BaseDispenser& operator=( BaseDispenser& ) = delete;

    //初始化
    void init();

    //运行分发器
    void run();
    //注册执行器
    void register_actuator( uint32_t uMessageID, BaseActuator& m_oActuator );
    //获取对应的执行器
    BaseActuator& get_actuator( uint32_t uMessageID );
    //处理请求
    void handle_request( Socket& client ) noexcept;
    // 消息ID转换函数
    virtual uint32_t request_to_result( uint32_t uMessageID );

//Static Member Function
public:
    
};

}
#endif
