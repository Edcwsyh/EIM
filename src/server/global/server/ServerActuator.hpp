/*
    > File Name: ServerActuator.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年03月23日 星期三 13时51分39秒
*/

#ifndef __SERVERACTUATOR_EDC__
#define __SERVERACTUATOR_EDC__

#include "BaseActuator.hpp"
#include "base/Singleton.hpp"
#include "network/Socket.hpp"

namespace EIM {

class ServerActuator : public Edc::BaseActuator, public Edc::Singleton<ServerActuator> {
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
    ServerActuator();
    explicit ServerActuator( ServerActuator& ) = delete;
    explicit ServerActuator( ServerActuator&& ) = delete;
    ~ServerActuator() = default;
    ServerActuator& operator=( ServerActuator& ) = delete;
    ServerActuator& operator=( ServerActuator&& ) = delete;

    virtual void init() override;

    virtual void handle_message(const baseproto::DataHead& oCSHead, const BaseProtocol& oCSReq, Edc::Socket& socket ) override;
    void handle_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID );
    void handle_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID );

//Static Member Function
public:
    
};

}

#endif
