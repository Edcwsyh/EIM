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
#include <cstdint>
#include <string>
#include <unordered_map>

namespace EIMStruct{

class User{
//Member Variables
private:
    //用户ID
    uint32_t m_ID;
    //账号
    uint32_t m_account;
    //用户名
    std::wstring m_name;
    //用户密码
    std::string m_password;
    //用户性别
    uint8_t m_gender;
    //生日
    uint64_t m_birthday;
    //好友列表
    std::unordered_map<uint32_t, User*> m_firendList;
    //连接的套接字
    Edc::Socket* m_socket;
    
//Static Member Variables
private:
    
//Member Function
public:
    User() = default;
    ~User();
//Static Member Function
public:
    
};

}
#endif
