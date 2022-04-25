/*
    > File Name: GlobalUserMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月11日 星期五 15时19分03秒
*/

#ifndef __GLOBALUSERMGR_EDC__
#define __GLOBALUSERMGR_EDC__

#include "BaseUser.hpp"
#include "BaseUserMgr.hpp"
#include "database/GlobalDBMgr.hpp"
#include "framework/GlobalErrorCode.h"
#include "GlobalUser.hpp"
#include "base/Singleton.hpp"
#include "exception/EdcBaseException.hpp"
#include "log/LogMgr.hpp"
#include <exception>
#include <memory>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace GlobalUserError {

enum UserError {
    //未找到用户, 805000
    ENM_NOT_FOUND_USER = ErrorCode::ENM_GLOBAL_USER_MOUDLE_BEGIN, 
};

}

namespace EIM {

class GlobalUserMgr : public Edc::BaseUserMgr, public Edc::Singleton<GlobalUserMgr> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    std::unordered_map<std::string, GlobalUser*> m_oUserAccountMap;
    std::unordered_map<uint64_t, GlobalUser*> m_oUserSocketMap;
    
//Static Member Variables
protected:
    
//Member Function
public:
    GlobalUserMgr() = default;
    ~GlobalUserMgr() = default;

    virtual void init() override;
    GlobalUser* get_user_by_id( uint64_t ullUserID ) const noexcept;
    GlobalUser* get_user_by_account( const std::string& oAccount ) const noexcept;
    GlobalUser* get_user_by_socketid( uint64_t ullSocketID ) const noexcept;
    /**
     * @description update_socket_id 更新用户的SocketID
     *  调用该接口必须保证用户对象是从UserMgr中获取的
     *
     * @param oUser
     * @param ullNewSocketID
     */
    void update_socket_id( GlobalUser& oUser, uint64_t ullNewSocketID ) noexcept;
    //删除SocketID
    void erase_socket_id( uint64_t ullSocketID ) noexcept;
    //删除用户
    virtual void erase_user(uint64_t ullUserID) noexcept override;
    void erase_user( const std::string& account ) noexcept;
    //插入用户
    void insert_user( std::unique_ptr<GlobalUser> pUser ) noexcept;

    void build_account_and_socket(); //构建账号表和Socket表
    void build_base( const GlobalDBMgr::PBUserList& oPBUserList ); //构建基础表

    std::vector<const GlobalUser*> find_form_username( const char* username ) const noexcept;
//Static Member Function
public:
    
};

inline GlobalUser* GlobalUserMgr::get_user_by_id( uint64_t ullUserID ) const noexcept {
    return dynamic_cast<GlobalUser*>( get_base_user( ullUserID ) );
}

inline GlobalUser* GlobalUserMgr::get_user_by_account( const std::string& oAccount ) const noexcept {
    auto oTarget = m_oUserAccountMap.find( oAccount );
    return m_oUserAccountMap.end() == oTarget ? nullptr : oTarget->second;
}

inline GlobalUser* GlobalUserMgr::get_user_by_socketid( uint64_t ullSocketID ) const noexcept {
    auto oTarget = m_oUserSocketMap.find( ullSocketID );
    return m_oUserSocketMap.end() == oTarget ? nullptr : oTarget->second;
}

}
#endif
