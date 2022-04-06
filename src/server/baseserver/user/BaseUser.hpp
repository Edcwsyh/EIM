/*
    > File Name: BaseUser.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月11日 星期五 14时20分39秒
*/

#ifndef __BASEUSER_EDC__
#define __BASEUSER_EDC__

#include <cstdint>
#include <string>
#include "base_user.pb.h"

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
    explicit BaseUser( const BaseUser& ) = default;
    explicit BaseUser( BaseUser&& ) = default;
    virtual ~BaseUser() = default;
    BaseUser& operator=( const BaseUser& ) = default;
    BaseUser& operator=( BaseUser&& ) = default;

    BaseUser( uint64_t ullUserID ) : m_ullUserID( ullUserID ) {  };

    //getter
    uint64_t get_userid() const noexcept { return m_ullUserID; };

    //setter
    void set_userid( uint64_t ullUserID ) noexcept { m_ullUserID = ullUserID; };

    //转换为协议用户对象
    //virtual baseproto::UserInfo to_protocol_user() const noexcept = 0; 暂时不用
    virtual void to_protocol_user( baseproto::UserInfo& oCSUser ) const noexcept = 0;
    virtual void from_protocol_user( const baseproto::UserInfo& oCSUser ) noexcept = 0;
    virtual std::string debug_info() const noexcept = 0;

//Static Member Function
public:
    
};

}
#endif
