/*
    > File Name: FriendActuator.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月13日 星期三 14时02分46秒
*/

#ifndef __FRIENDACTUATOR_EDC__
#define __FRIENDACTUATOR_EDC__

#include "framework/BaseActuator.hpp"
#include "base/Singleton.hpp"

namespace Service {

class FriendActuator : public Edc::BaseActuator, public Edc::Singleton<FriendActuator> {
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
    FriendActuator();
    ~FriendActuator() = default;
    FriendActuator& operator=( const FriendActuator& ) = default;

    virtual void init() override;

    virtual void handle_client_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) override;
    virtual void handle_server_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) override;
//Static Member Function
public:
    
};

}

#endif
