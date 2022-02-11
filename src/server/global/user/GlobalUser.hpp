/*
    > File Name: GlobalUser.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月11日 星期五 15时02分44秒
*/

#ifndef __GLOBALUSER_EDC__
#define __GLOBALUSER_EDC__

#include "BaseUser.hpp"
#include "string"
#include <utility>

namespace EIM {

class GlobalUser : public Edc::BaseUser {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    uint64_t m_ullSocketID; //套接字ID
    std::string m_account; //账号
    std::string m_password; //密码
    
//Static Member Variables
protected:
    
//Member Function
public:
    GlobalUser() = default;
    GlobalUser( GlobalUser& ) = default;
    GlobalUser( GlobalUser&& ) = default;
    ~GlobalUser() = default;
    GlobalUser& operator=( GlobalUser& ) = default;
    GlobalUser& operator=( GlobalUser&& ) = default;

    //setter
    void set_socket_id( uint64_t ullSocketID ) noexcept { m_ullSocketID = ullSocketID; };
    void set_account( std::string&& account ) noexcept { m_account = std::forward<std::string>( account ); };
    void set_password( std::string&& password ) noexcept { m_account = std::forward<std::string>( password ); };
    //getter
    uint64_t get_socket_id() const noexcept { return m_ullSocketID; };
    const std::string& get_account() const noexcept { return m_account; };
    const std::string& get_password() const noexcept { return m_password; };
//Static Member Function
public:
    
};

}
#endif
