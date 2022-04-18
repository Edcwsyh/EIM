/*
    > File Name: ServerActuator.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月06日 星期三 13时55分53秒
*/

#ifndef __SERVERACTUATOR_EDC__
#define __SERVERACTUATOR_EDC__

#include "framework/BaseActuator.hpp"
#include "base/Singleton.hpp"

namespace Service {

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
    explicit ServerActuator( const ServerActuator& ) = delete;
    explicit ServerActuator( ServerActuator&& ) = delete;
    ~ServerActuator() = default;
    ServerActuator& operator=( const ServerActuator& ) = default;
    ServerActuator& operator=( ServerActuator&& ) = delete;

    virtual void init() override;

    virtual void handle_server_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) override;
    virtual void handle_server_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) override;
//Static Member Function
public:
    
};

}

#endif
