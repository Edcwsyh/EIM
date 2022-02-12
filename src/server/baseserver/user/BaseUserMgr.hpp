/*
    > File Name: BaseUserMgr.hpp 基础用户管理器模块
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月11日 星期五 14时26分33秒
*/

#ifndef __BASEUSERMGR_EDC__
#define __BASEUSERMGR_EDC__

#include "BaseUser.hpp"
#include "exception/LogException.hpp"
#include <unordered_map>
#include <memory>
#include <utility>

namespace Edc {

class BaseUserMgr {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    std::unordered_map<uint64_t, std::unique_ptr<BaseUser>> m_oUserMap;
    
//Static Member Variables
protected:
    
//Member Function
public:
    BaseUserMgr() = default;
    BaseUserMgr( BaseUserMgr& ) = delete;
    BaseUserMgr( BaseUserMgr&& ) = delete;
    virtual ~BaseUserMgr() = default;
    BaseUserMgr& operator=( BaseUserMgr& ) = delete;
    BaseUserMgr& operator=( BaseUserMgr&& ) = delete;

    virtual void init() = 0;
    void earse_user( uint64_t ullUserID ) ;
protected:
    //TODO 以下接口不直接使用，继承该类后应该额外封装
    //将通过ID获取用户
    BaseUser* get_base_user( uint64_t ullUserID ) const noexcept;
    //将某个用户添加到哈希表
    void add_base_user( std::unique_ptr<BaseUser> user ) ;
    //将某个用户用哈希表中移除
//Static Member Function
public:
    
};

inline BaseUser* BaseUserMgr::get_base_user( uint64_t ullUserID ) const noexcept {
    auto oTarget = m_oUserMap.find( ullUserID );
    return m_oUserMap.end() == oTarget ? nullptr : oTarget->second.get();
}

inline void BaseUserMgr::add_base_user( std::unique_ptr<BaseUser> user ) {
    auto oRes = m_oUserMap.insert( std::make_pair( user->get_userid(), std::move( user ) ) );
    if ( !oRes.second ) {
        throw EdcLogException( -1, "A conflict occurred while inserting a user hash table, user id : %llu", 
                oRes.first->second->get_userid() );
    }
}

inline void BaseUserMgr::earse_user( uint64_t ullUserID ) {
    m_oUserMap.erase( ullUserID );
}

}
#endif
