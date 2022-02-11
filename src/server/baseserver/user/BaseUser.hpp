/*
    > File Name: BaseUser.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月11日 星期五 14时20分39秒
*/

#ifndef __BASEUSER_EDC__
#define __BASEUSER_EDC__

#include <cstdint>

namespace Edc {

class BaseUser {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    uint64_t m_ullUserID;
    
//Static Member Variables
protected:
    
//Member Function
public:
    BaseUser() = default;
    BaseUser( BaseUser& ) = default;
    BaseUser( BaseUser&& ) = default;
    virtual ~BaseUser() = default;
    BaseUser& operator=( BaseUser& ) = default;
    BaseUser& operator=( BaseUser&& ) = default;

    BaseUser( uint64_t ullUserID ) : m_ullUserID( ullUserID ) {  };

    //getter
    uint64_t get_userid() const noexcept { return m_ullUserID; };

    //setter
    void set_userid( uint64_t ullUserID ) noexcept { m_ullUserID = ullUserID; };
//Static Member Function
public:
    
};

}
#endif
