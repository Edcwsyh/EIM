/*
    > File Name: User.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月21日 星期一 11时34分31秒
*/

#ifndef __USER_EDC__
#define __USER_EDC__

#include "user/BaseUser.hpp"
#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>

namespace Service {

class User : public Edc::BaseUser {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    std::string m_sAccount;
    std::string m_sName;
    std::string m_sPassword;
    uint8_t     m_bGender;
    uint64_t    m_ullBirthday;
    uint64_t    m_ullSocketID;
    std::unordered_set<uint64_t> m_oFriendList; //好友列表
    std::unordered_set<uint64_t> m_oVerifyMap; //验证队列
    
//Static Member Variables
protected:
    
//Member Function
public:
    User() = default;
    explicit User( const User& ) = delete;
    explicit User( User&& ) = default;
    ~User() = default;
    User& operator=( const User& ) = default;
    User& operator=( User&& ) = default;

    User( uint32_t ID, std::string_view account, std::string_view name, std::string_view password, 
          uint32_t m_gender, uint64_t m_birthday  );

    // get
    const std::string& get_account() const noexcept { return m_sAccount; };
    const std::string& get_name() const noexcept { return m_sName; };
    const std::string& get_password() const noexcept { return m_sPassword; };
    uint8_t get_gender() const noexcept { return m_bGender; };
    uint64_t get_birthday() const noexcept { return m_ullBirthday; };
    uint64_t get_socketid() const noexcept { return m_ullSocketID; };

    // set
    void set_account( std::string_view account ) noexcept { m_sAccount = account; };
    void set_name( std::string_view name ) noexcept { m_sName = name; };
    void set_password( std::string_view password ) noexcept { m_sPassword = password; };
    void set_gender( uint8_t gender ) noexcept { m_bGender = gender; };
    void set_birthday( uint64_t birthday ) noexcept { m_ullBirthday = birthday; };
    void set_socketid( uint64_t socketid ) noexcept { m_ullSocketID = socketid; };

    //转化为协议对象
    virtual void to_protocol_user( baseproto::UserInfo& oCSUser ) const override;
    // 从协议对象转换
    virtual void from_protocol_user( const baseproto::UserInfo& oCSUser ) noexcept override;
    //调试信息
    virtual std::string debug_info() const noexcept override;
    //添加好友
    bool add_friend( uint64_t ullUserID );
    //删除好友
    void delete_friend( uint64_t ullUserID );
    //检测好友
    bool is_friend( uint64_t ullUserID ) const noexcept;
    //验证好友添加
    bool verify_add_friend( uint64_t ullUserID );
    //添加好友请求验证
    bool add_friend_verify_info( uint64_t ullUserID );

//Static Member Function
public:
    
};

inline bool User::is_friend( uint64_t ullUserID ) const noexcept {
    return m_oFriendList.count( ullUserID );
}

inline bool User::add_friend( uint64_t ullUserID ) {
    return m_oFriendList.insert( ullUserID ).second;
}

inline void User::delete_friend( uint64_t ullUserID ) {
    m_oFriendList.erase( ullUserID );
}

inline bool User::verify_add_friend( uint64_t ullUserID ) {
    bool bResult = m_oVerifyMap.count( ullUserID );
    if ( bResult ) {
        m_oVerifyMap.erase( ullUserID );
    }
    return bResult;
}

inline bool User::add_friend_verify_info( uint64_t ullUserID ) {
    return m_oVerifyMap.insert( ullUserID ).second;
}

}
#endif
