/*
    > File Name: UserMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月11日 星期五 15时19分03秒
*/

#ifndef __GLOBALUSERMGR_EDC__
#define __GLOBALUSERMGR_EDC__

#include "User.hpp"
#include "user/BaseUserMgr.hpp"
#include "base/Singleton.hpp"
#include "FrameworkErrorCode.h"
#include "exception/EdcBaseException.hpp"
#include "log/LogMgr.hpp"
#include <exception>
#include <memory>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace Edc::UserError {

enum UserError {
    //未找到用户, 805000
    ENM_NOT_FOUND_USER = ErrorCode::ENM_BASE_USER_MGR_START, 
};

}

namespace Service {

class UserMgr : public Edc::BaseUserMgr, public Edc::Singleton<UserMgr> {
//Type
public:
    
//Constant
public:
protected:
    constexpr static uint32_t READY_VALUE = 0B1;
    
//Member Variables
protected:
    std::unordered_map<std::string, User*> m_oUserAccountMap;
    std::unordered_map<uint64_t, User*> m_oUserSocketMap;
    uint32_t m_uReady;
    
//Static Member Variables
protected:
    
//Member Function
public:
    UserMgr() = default;
    ~UserMgr() = default;

    virtual void init() override;
    User* get_user_by_id( uint64_t ullUserID ) const noexcept;
    User* get_user_by_account( const std::string& oAccount ) const noexcept;
    User* get_user_by_socketid( uint64_t ullSocketID ) const noexcept;
    /**
     * @description update_socket_id 更新用户的SocketID
     *  调用该接口必须保证用户对象是从UserMgr中获取的
     *
     * @param oUser
     * @param ullNewSocketID
     */
    void update_socket_id( User& oUser, uint64_t ullNewSocketID ) noexcept;
    //删除SocketID
    void erase_socket_id( uint64_t ullSocketID ) noexcept;
    //删除用户
    virtual void erase_user(uint64_t ullUserID) noexcept override;
    void erase_user( const std::string& account ) noexcept;
    //插入用户
    void insert_user( std::unique_ptr<User> pUser ) noexcept;

    void build_account_and_socket(); //构建账号表和Socket表
    void build_base( std::vector<std::unique_ptr<User>> oUserList ); //构建基础表

    // 判断两个用户是否为好友
    bool is_friend( uint64_t ullUserID_1, uint64_t ullUserID_2 ) const noexcept;
//Static Member Function
public:
    
};

inline User* UserMgr::get_user_by_id( uint64_t ullUserID ) const noexcept {
    return dynamic_cast<User*>( get_base_user( ullUserID ) );
}

inline User* UserMgr::get_user_by_account( const std::string& oAccount ) const noexcept {
    auto oTarget = m_oUserAccountMap.find( oAccount );
    return m_oUserAccountMap.end() == oTarget ? nullptr : oTarget->second;
}

inline User* UserMgr::get_user_by_socketid( uint64_t ullSocketID ) const noexcept {
    auto oTarget = m_oUserSocketMap.find( ullSocketID );
    return m_oUserSocketMap.end() == oTarget ? nullptr : oTarget->second;
}

}
#endif
