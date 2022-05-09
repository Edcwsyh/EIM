/*
    > File Name: GlobalUser.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月11日 星期五 15时02分44秒
*/

#ifndef __GLOBALUSER_EDC__
#define __GLOBALUSER_EDC__

#include "BaseUser.hpp"
#include "base_user.pb.h"
#include "string"
#include <utility>

namespace EIM {

class GlobalUserMgr;

class GlobalUser : public Edc::BaseUser {
//Type
public:
    
//Constant
public:
    static constexpr uint32_t MAX_BUFFER_SIZE = 512;
protected:
    
//Member Variables
protected:
    uint64_t m_ullSocketID; //套接字ID
    uint64_t m_ullServerID; //所在的服务器ID
    std::string m_account; //账号
    std::string m_password; //密码
    std::string m_username; //昵称
    uint64_t m_birthday;
    uint8_t m_gender;
    
//Static Member Variables
protected:
    
//Member Function
public:
    GlobalUser() = default;
    explicit GlobalUser( const GlobalUser& ) = default;
    explicit GlobalUser( GlobalUser&& ) = default;
    ~GlobalUser() = default;
    GlobalUser& operator=( const GlobalUser& ) = default;
    GlobalUser& operator=( GlobalUser&& ) = default;

    bool is_online() const noexcept { return m_ullServerID; }

    virtual std::string debug_info() const noexcept override;
    void to_base_protocol(baseproto::UserInfo& oCSUser) const noexcept;
    virtual void to_protocol_user( baseproto::UserInfo& oCSUser ) const noexcept override;
    virtual void from_protocol_user( const baseproto::UserInfo& oCSUser ) noexcept override;
    // 通过protocol修改用户对象(此接口不允许修改id和account )
    void from_protocol_modify( const baseproto::UserInfo& oCSUser ) noexcept;

    //setter
private:
    //禁止直接修改SocketID，应通过GlobalUserMgr::update_socket_id修改SocketID
    void set_socket_id( uint64_t ullSocketID ) noexcept { m_ullSocketID = ullSocketID; };
public:
    void set_server_id( uint64_t ullServerID ) noexcept { m_ullServerID = ullServerID; };
    void set_account( std::string&& account ) noexcept { m_account = std::forward<std::string>( account ); };
    void set_account( const std::string& account ) noexcept { m_account = account; };
    void set_password( std::string&& password ) noexcept { m_password = std::forward<std::string>( password ); };
    void set_password( const std::string& password ) noexcept { m_password = password; };
    void set_username ( const std::string& username ) noexcept { m_username = username; };
    void set_birthday( uint64_t birthday ) noexcept { m_birthday = birthday; };
    void set_gender( uint8_t gender ) noexcept { m_gender = gender; };
    //getter
    uint64_t get_socket_id() const noexcept { return m_ullSocketID; };
    uint64_t get_server_id() const noexcept { return m_ullServerID; };
    const std::string& get_account() const noexcept { return m_account; };
    const std::string& get_password() const noexcept { return m_password; };
    const std::string& get_username() const noexcept { return m_username; };
    uint64_t get_birthday() const noexcept { return m_birthday; };
    uint8_t get_gender() const noexcept { return m_gender; }
//Static Member Function
public:

//friend
public:
    friend class GlobalUserMgr;
    
};

}
#endif
