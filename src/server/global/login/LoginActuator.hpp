/*
    > File Name: LoginActuator.hpp 登录执行器
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月25日 星期二 17时57分05秒
*/

#ifndef __LOGINACTUATOR_EDC__
#define __LOGINACTUATOR_EDC__

#include "BaseActuator.hpp"
#include "base/Singleton.hpp"
#include <functional>
#include <google/protobuf/message.h>
#include <unordered_map>
#include <utility>

namespace cs {
class CSPkg;
}

namespace EIM{

class LoginActuator : public Edc::BaseActuator, public Edc::Singleton<LoginActuator> {
//Type
public:
    typedef ::google::protobuf::Message BaseProtocol;
    typedef std::function<void(BaseProtocol&, BaseProtocol&)> FuncType;
    
//Constant
public:
protected:
    
//Member Variables
protected:
    std::unordered_map<uint32_t, FuncType> m_oFuncMap;
    
//Static Member Variables
protected:
    
//Member Function
private:
    LoginActuator();
public:
    ~LoginActuator() = default;
    LoginActuator& operator=( LoginActuator& ) = default;

    /**
     * @description register_protocol 注册协议
     *
     * @param uProtocolID 协议ID
     * @param pReq 协议请求体
     * @param pRes 协议请求结果
     * @param func 该协议调用的处理函数
     * @param bManage 是否将pReq与pRes交由执行器进行管理(析构时会delete)
     */
    void register_protocol( uint32_t uProtocolID, BaseProtocol* pReq, BaseProtocol* pRes, FuncType&& func, bool bManage = false );
    virtual void handle_message(uint32_t uMessageID, BaseProtocol& oCSReq, BaseProtocol& oCSRes );

    virtual void init();
//Static Member Function
public:
    
};


inline void LoginActuator::register_protocol( uint32_t uProtocolID, BaseProtocol* pReq, BaseProtocol* pRes, 
        FuncType&& func, bool bManage ) 
{
    register_message( uProtocolID, pReq, pRes, bManage );
    //若发生冲突register_message必然会抛出异常，下面的插入是必定成功的
    m_oFuncMap.insert( std::make_pair( uProtocolID, std::move(func) ) ) ;
}

}
#endif
