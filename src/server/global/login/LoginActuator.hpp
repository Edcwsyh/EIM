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
    
//Constant
public:
protected:
    
//Member Variables
protected:
    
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
    virtual void handle_message(uint32_t uMessageID, BaseProtocol& oCSReq, BaseProtocol& oCSRes );

    void handle_request(uint32_t uMessageID, BaseProtocol& oCSReq, BaseProtocol& oCSRes);

    virtual void init();
//Static Member Function
public:
    
};


}
#endif
