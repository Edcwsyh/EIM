/*
    > File Name: BaseFactory.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月29日 星期三 15时42分34秒
*/

#ifndef __BASEFACTORY_EDC__
#define __BASEFACTORY_EDC__

#include <cstdint>

namespace Edc{

template<typename BaseClass>
class BaseFactory {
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
    BaseFactory() = default;
    BaseFactory( BaseFactory& ) = default;
    BaseFactory( BaseFactory&& ) = default;
    ~BaseFactory() = default;
    BaseFactory& operator=( BaseFactory& ) = default;
    BaseFactory& operator=( BaseFactory&& ) = default;

    //通过"订单"创造一件"商品"
    virtual BaseClass* make( uint32_t orderID ) const noexcept = 0;

//Static Member Function
public:
    
};

}
#endif
