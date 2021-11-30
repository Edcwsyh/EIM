/*
    > File Name: User.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月26日 星期五 18时50分17秒
*/

#ifndef __USER_EDC__
#define __USER_EDC__

#include "Socket.hpp"
#include "EIMException.hpp"
#include "cs_friend.pb.h"
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <string>
#include <sys/socket.h>
#include <unordered_map>
#include <utility>
#include <vector>

namespace EIMStruct{

class Group;

class User{
private:
    constexpr static int USER_STATE_OFFLINE = -1; //用户状态-离线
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
    std::unordered_map<uint32_t, User*>* m_friendList;
    //群聊列表
    std::vector<uint64_t>* m_groupList;
    //连接的套接字
    Edc::Socket* m_socket;

    //任务执行计数器
    //防止用户断开连接时仍有未完成的任务
    //可用于标明用户是否处于在线状态
    std::atomic_int32_t m_taskCounter;
    
//Static Member Variables
private:
    
//Member Function
public:
    User() = default;
    explicit User( User& ) = delete; //禁用拷贝初始化
    User( uint32_t ID, uint32_t account, std::string& name, std::string& password, 
          uint32_t m_gender, uint64_t m_birthday  );
    ~User();

    uint32_t get_id() const noexcept { return m_ID; }

    void set_socket( Edc::Socket&& socket );
    void set_firend_list( std::unordered_map<uint32_t, User*>&& friendList );
    void set_group_list( std::vector<uint64_t>&& groupList );

    const Edc::Socket& get_socket() const;
    const std::unordered_map<uint32_t, User*>& get_friend_list() const;
    const std::vector<uint64_t>& get_group_list() const;

    //登录
    void login();
    //登出
    void logout();
    //判断玩家是否在线
    bool online() const noexcept { return m_taskCounter != USER_STATE_OFFLINE; };

    //数据修改
    //删除好友
    void delete_friend( uint32_t account ) noexcept;
    //添加好友
    void add_firend( User& user );
    //加入群聊
    void join_group( uint64_t groupAccount ) noexcept;
    //退出群聊
    void exit_group( uint64_t groupAccount ) noexcept;

    //转化为协议结构
    cs::CSUserInfo to_protobuf() const;
    void to_protobuf( cs::CSUserInfo& userInfo ) const;
//Static Member Function
public:
    
};

inline void User::set_firend_list( std::unordered_map<uint32_t, User*>&& friendList ) {
    if ( nullptr == m_friendList ) {
        m_friendList = new std::unordered_map<uint32_t, User*>( std::move( friendList ) );
    } else {
        *m_friendList = std::move(friendList);
    }
}

inline void User::set_group_list( std::vector<uint64_t>&& groupList ) {
    if ( nullptr == m_friendList ) {
        m_groupList = new std::vector<uint64_t>( std::move( groupList ) );
    } else {
        *m_groupList = std::move( groupList );
    }
}

inline void User::set_socket( Edc::Socket&& socket ) {
    if ( nullptr == m_socket ) {
        m_socket = new Edc::Socket( std::move( socket ) );
    } else {
        *m_socket = std::move( socket );
    }
}

inline const Edc::Socket& User::get_socket() const {
    if ( !online() ) {
        throw EIMLogException( "struct", "The user is offline, ID : %u, account : %u, name : %s", 
                m_ID, m_account, m_name.c_str() );
    }
    return *m_socket;
}

inline const std::unordered_map<uint32_t, User*>& User::get_friend_list() const {
    if ( !online() ) {
        throw EIMLogException( "struct", "The user is offline, ID : %u, account : %u, name : %s", 
                m_ID, m_account, m_name.c_str() );
    }
    return *m_friendList;
}

inline const std::vector<uint64_t>& User::get_group_list() const {
    if ( !online() ) {
        throw EIMLogException( "struct", "The user is offline, ID : %u, account : %u, name : %s", 
                m_ID, m_account, m_name.c_str() );
    }
    return *m_groupList;
}

inline void User::delete_friend( uint32_t account ) noexcept {
    m_friendList->erase( account );
}

inline void User::add_firend( User& user ) {
    auto result = m_friendList->insert( std::make_pair( user.m_account, &user ) );
    if ( !result.second ) {
        const EIMStruct::User& conflictUser = *result.first->second;
        EIMLogException( "struct", "Add a user send conflict, conflict account : %u,\
                        old friend info : { ID : %u, name : %s },\
                        new friend info : { ID : %u, name : %s }", 
                        user.m_account, conflictUser.m_ID, conflictUser.m_name.c_str(), 
                        user.m_ID, user.m_name.c_str() 
        );
    }
}

inline void User::join_group( uint64_t groupAccount ) noexcept {
    m_groupList->push_back( groupAccount );
}

inline void User::exit_group( uint64_t groupAccount ) noexcept {
    for ( auto iter = m_groupList->begin(); m_groupList->end() != iter; ++iter ) {
        if ( *iter == groupAccount ) {
            m_groupList->erase( iter );
            break;
        }
    }
}

}
#endif
