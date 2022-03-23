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
#include "base_message.pb.h"
#include "network/Socket.hpp"
#include "framework/GlobalErrorCode.h"
#include <functional>
#include <google/protobuf/message.h>
#include <unordered_map>
#include <utility>

namespace cs {
class CSPkg;
}

namespace LoginError {

enum LoginErrorCode {
    // 拒绝处理该类型的协议，804000
    ERROR_REFUSED_PROTOCOL_TYPE = ErrorCode::ENM_GLOBAL_LOGIN_MOUDLE_BEGIN, 
};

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

    virtual void handle_message(const baseproto::DataHead& oCSHead, const BaseProtocol& oCSReq, Edc::Socket& socket ) override;

    //处理请求类协议
    void handle_request(uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, Edc::Socket& socket);

    //处理回包类协议
    void handle_back_package( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSRes, uint32_t ullSocketID );

    virtual void init() override;
//Static Member Function
public:
    
};


}
#endif
