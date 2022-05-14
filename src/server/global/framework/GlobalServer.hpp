/*
    > File Name: GlobalServer.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月14日 星期一 10时20分11秒
*/

#ifndef __GLOBALSERVER_EDC__
#define __GLOBALSERVER_EDC__

#include "BaseServer.hpp"

namespace EIM {

class GlobalServer : public Edc::BaseServer {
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
    GlobalServer() = default;
    GlobalServer( GlobalServer& ) = default;
    GlobalServer( GlobalServer&& ) = default;
    ~GlobalServer() = default;
    GlobalServer& operator=( GlobalServer& ) = default;
    GlobalServer& operator=( GlobalServer&& ) = default;

//Static Member Function
public:
    
};

}
#endif
