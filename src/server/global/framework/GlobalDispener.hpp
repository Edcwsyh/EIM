/*
    > File Name: GlobalDispener.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月25日 星期二 15时11分19秒
*/

#ifndef __GLOBALDISPENER_EDC__
#define __GLOBALDISPENER_EDC__

#include "BaseDispenser.hpp"
#include "base/Singleton.hpp"

namespace EIM{

class GlobalDispener : public Edc::BaseDispenser, public Edc::Singleton<GlobalDispener> {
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
private:
    GlobalDispener() = default;
public:
    virtual ~GlobalDispener() = default;
    virtual void init();
//Static Member Function
public:
    
};

}
#endif
