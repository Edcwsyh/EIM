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
#include "network/Socket.hpp"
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

    virtual void handle_message(uint32_t uSeqID, uint32_t uMessageID, BaseProtocol& oCSReq, BaseProtocol& oCSRes, Edc::Socket& socket );

    void handle_request(uint32_t uSeqID, uint32_t uMessageID, BaseProtocol& oCSReq, BaseProtocol& oCSRes, Edc::Socket& socket);

    virtual void init();
//Static Member Function
public:
    
};


}
#endif
