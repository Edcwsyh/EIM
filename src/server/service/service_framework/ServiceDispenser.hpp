/*
    > File Name: ServiceDispenser.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Sun Apr  3 16:05:18 2022
*/

#ifndef __SERVICEDISPENSER_EDC__
#define __SERVICEDISPENSER_EDC__

#include "base/Singleton.hpp"
#include "framework/BaseDispenser.hpp"
#include "MessageMgr.hpp"

namespace Service {

class ServiceDispenser : public Edc::BaseDispenser, public Edc::Singleton<ServiceDispenser> {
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
    ServiceDispenser() = default;
    virtual ~ServiceDispenser() = default;

    virtual void actuator_init() override;

    virtual void disconnect( Edc::Socket& oSocket ) override;
//Static Member Function
public:
    
};

}
#endif
