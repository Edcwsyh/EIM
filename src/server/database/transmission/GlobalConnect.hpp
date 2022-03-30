/*
    > File Name: GlobalConnect.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Wed Mar 30 13:37:24 2022
*/

#ifndef __GLOBALCONNECT_EDC__
#define __GLOBALCONNECT_EDC__

#include <cstdint>
#include <string>
#include "base/Singleton.hpp"

namespace DB {

class GlobalConnect : public Edc::Singleton<GlobalConnect> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    uint64_t m_ullSocketID;
    std::string m_oPassword;
    
//Static Member Variables
protected:
    
//Member Function
public:
    GlobalConnect();
    explicit GlobalConnect( GlobalConnect& ) = delete;
    explicit GlobalConnect( GlobalConnect&& ) = delete;
    ~GlobalConnect() = default;
    GlobalConnect& operator=( GlobalConnect& ) = default;
    GlobalConnect& operator=( GlobalConnect&& ) = delete;

    void init();
//Static Member Function
public:
    
};

}
#endif
