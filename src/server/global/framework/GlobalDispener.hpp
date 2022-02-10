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
private:
    GlobalDispener() = default;
public:
    virtual ~GlobalDispener() = default;
    // 初始化
    virtual void init();
    // 处理新的请求
    virtual void handle_connect_request( Edc::Socket& socket );
    // 断开某一连接
    virtual void disconnect( Edc::Socket* socket );
//Static Member Function
public:
    
};

}
#endif
