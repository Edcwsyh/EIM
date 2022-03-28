/*
    > File Name: DBDispenser.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月22日 星期二 17时43分56秒
*/

#ifndef __DBDISPENSER_EDC__
#define __DBDISPENSER_EDC__

#include "base/Singleton.hpp"
#include "framework/BaseDispenser.hpp"

namespace DB {

class DBDispener : public Edc::BaseDispenser, public Edc::Singleton<DBDispener>{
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
    DBDispener() = default;
    virtual ~DBDispener() = default;

    virtual void actuator_init() override;
//Static Member Function
public:
    
};

}
#endif
