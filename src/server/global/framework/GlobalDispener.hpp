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
#include "network/Socket.hpp"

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
public:
    virtual ~GlobalDispener() = default;
    GlobalDispener() = default;
    virtual void system_manager_init() override;
    // 重写执行器初始化函数
    virtual void actuator_init() override;
    //断开套接字
    virtual void disconnect( Edc::Socket& oSocket ) override;
//Static Member Function
public:
    
};

}
#endif
