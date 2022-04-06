/*
    > File Name: DBActuator.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月23日 星期三 20时01分32秒
*/

#include "base/Singleton.hpp"
#include "framework/BaseActuator.hpp"

#ifndef __DBACTUATOR_EDC__
#define __DBACTUATOR_EDC__

namespace DB {

class DBActuator : public Edc::BaseActuator, public Edc::Singleton<DBActuator>{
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
    DBActuator();
    explicit DBActuator( const DBActuator& ) = delete;
    explicit DBActuator( DBActuator&& ) = delete;
    virtual ~DBActuator() = default;
    DBActuator& operator=( const DBActuator& ) = default;
    DBActuator& operator=( DBActuator&& ) = delete;

    virtual void init() override;

    virtual void handle_server_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) override;
    virtual void handle_server_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) override;

//Static Member Function
public:
    
};

}
#endif
