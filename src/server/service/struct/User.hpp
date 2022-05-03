/*
    > File Name: User.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月21日 星期一 11时34分31秒
*/

#ifndef __USER_EDC__
#define __USER_EDC__

#include "base_user.pb.h"
#include "base_user_message.pb.h"
#include "log/LogMgr.hpp"
#include "user/BaseUser.hpp"
#include <cstdint>
#include <cstdlib>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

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
    mutable uint64_t    m_ullVerify; //验证值
    std::unordered_set<uint64_t> m_oFriendList; //好友列表
    std::unordered_map<uint32_t, baseproto::UserMessage> m_oMessageMap; //持久化消息表
    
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
    uint64_t get_verify() const noexcept { return m_ullVerify; }

    std::unordered_map<uint32_t, baseproto::UserMessage>& get_message_list() { return m_oMessageMap; }

    // set
    void set_account( std::string_view account ) noexcept { m_sAccount = account; };
    void set_name( std::string_view name ) noexcept { m_sName = name; };
    void set_password( std::string_view password ) noexcept { m_sPassword = password; };
    void set_gender( uint8_t gender ) noexcept { m_bGender = gender; };
    void set_birthday( uint64_t birthday ) noexcept { m_ullBirthday = birthday; };
    void set_socketid( uint64_t socketid ) noexcept { m_ullSocketID = socketid; };
    void set_verify( uint64_t ullVerify ) noexcept { m_ullVerify = ullVerify; }

    //转化为协议对象
    virtual void to_protocol_user( baseproto::UserInfo& oCSUser ) const override;
    //转化为协议对象( 包含消息 )
    void to_protocol_and_msg( baseproto::UserInfo& oCSUser ) const;
    //只转换基本的信息
    void to_base_protobuf( baseproto::UserInfo& oPBUser ) const;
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
    bool verify_friend_request( uint32_t msgIdx,  uint64_t ullUserID );
    //添加好友请求验证
    bool add_friend_verify_info( const baseproto::UserMessage& oMsg );
    // 生成一个随机验证值并返回
    uint64_t generate_verify() const  noexcept;
    // 验证登录
    bool verify_login( uint64_t ullVerify ) const  noexcept;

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

inline bool User::add_friend_verify_info ( const baseproto::UserMessage& oMsg ) {
    return m_oMessageMap.insert( std::make_pair( m_oMessageMap.size(), oMsg ) ).second;
}

inline uint64_t User::generate_verify() const noexcept {
    m_ullVerify = rand();
    return m_ullVerify;
}

inline bool User::verify_login( uint64_t ullVerify ) const noexcept {
    if ( !m_ullVerify ) {
        return false;
    }
    if ( ullVerify == m_ullVerify ) {
        m_ullVerify = 0;
        return true;
    }
    return false;
}

}
#endif
