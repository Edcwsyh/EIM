/*
    > File Name: User.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月26日 星期五 18时50分17秒
*/

#ifndef __USER_EDC__
#define __USER_EDC__

#include "ChatInfo.hpp" 
#include "Socket.hpp"
#include "cs_friend.pb.h"
#include <algorithm>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <utility>

namespace EIMStruct{

class User{
//Member Variables
private:
    //用户ID
    uint32_t m_ID;
    //账号
    uint32_t m_account;
    //用户名
    std::string m_name;
    //用户密码
    std::string m_password;
    //用户性别
    uint8_t m_gender;
    //生日
    uint64_t m_birthday;
    //好友列表
    std::unordered_map<uint32_t, User*> m_friendList;
    //连接的套接字
    Edc::Socket* m_socket;
    
//Static Member Variables
private:
    
//Member Function
public:
    User() = default;
    User( uint32_t ID, uint32_t account, std::string& name, std::string& password, 
          uint32_t m_gender, uint64_t m_birthday  );
    ~User();

    void set_socket( Edc::Socket&& socket );
    void set_firend_list( std::unordered_map<uint32_t, User*>& friendList );

    const Edc::Socket& get_socket() const noexcept { return *m_socket; };
    const std::unordered_map<uint32_t, User*> get_friend_list() const noexcept { return m_friendList; };

    void login();
    void logout();
//Static Member Function
public:
    
};

inline void User::set_firend_list( std::unordered_map<uint32_t, User*>& friendList ) {
    m_friendList = std::move( friendList );
}

inline void User::set_socket( Edc::Socket&& socket ) {
    if ( nullptr == m_socket ) {
        m_socket = new Edc::Socket( std::move( socket ) );
    } else {
        *m_socket = std::move( socket );
    }
}

}
#endif
