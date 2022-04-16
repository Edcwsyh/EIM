/*
    > File Name: ChatActuator.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月16日 星期六 14时50分50秒
*/

#ifndef __CHATACTUATOR_EDC__
#define __CHATACTUATOR_EDC__

#include "framework/BaseActuator.hpp"
#include "base/Singleton.hpp"

namespace Service {

class ChatActuator : public Edc::BaseActuator, public Edc::Singleton<ChatActuator> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    
//Static Member Variables
protected:
    
//Member Function
public:
    ChatActuator();
    ~ChatActuator() = default;
    ChatActuator& operator=( const ChatActuator& ) = default;

    virtual void init() override;

    virtual void handle_client_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) override;

//Static Member Function
public:
    
};

}

#endif
