/*
    > File Name: UserMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月11日 星期五 16时55分20秒
*/

#include "UserMgr.hpp"
#include "BaseUser.hpp"
#include "exception/LogException.hpp"
#include "log/LogMgr.hpp"
#include "User.hpp"
#include <memory>
#include <unordered_map>
#include <utility>

namespace EIM {

void UserMgr::init() {
    m_uReady = 0;
    //TODO 从数据库中读取用户数据
}

void UserMgr::build_base( std::vector<std::unique_ptr<Edc::User>> oUserList ) {
    for ( auto& pUser : oUserList ) {
        m_oUserMap.emplace( pUser->get_userid(), std::move( pUser ) );
    }
}

void UserMgr::build_account_and_socket() {
    for( auto& [ ullUserID, pBaseUser ] : m_oUserMap ) {
        Edc::User* pUser = dynamic_cast<Edc::User*>( pBaseUser.get() );
        if ( !pUser ) {
            LOG_ERR( "Pointer in user table is null!, user id : %llu", ullUserID );
            continue;
        }
        auto oAccountRes = 
            m_oUserAccountMap.insert( std::make_pair( pUser->get_account(), pUser ) );
        if ( !oAccountRes.second ) {
            LOG_ERR( "A conflict occurred while inserting the account hash table, account : %s", 
                pUser->get_account().c_str() );
        }
        auto oSocketRes = 
            m_oUserSocketMap.insert( std::make_pair( pUser->get_socketid(), pUser ) );
        if ( !oSocketRes.second ) {
            LOG_ERR( "A conflict occurred while inserting the socket hash table, socket id : %s", 
                pUser->get_socketid() );
        }
    }
}

void UserMgr::insert_user( std::unique_ptr<Edc::User> pUser ) noexcept {
    //先插入base表再插入账号表
    Edc::User* pBackUser = pUser.get(); //提前原始指针
    try {
        add_base_user( std::move( pUser ) );
    } catch ( Edc::BaseException& e ) {
        BASE_LOG_ERR( "Framework error : %s", e.what() );
        return ;
    } catch ( std::exception& e ) {
        LOG_ERR( "System error : %s", e.what() );
        return ;
    }
    {
        auto oRes = m_oUserAccountMap.insert( std::make_pair( pBackUser->get_account(), pBackUser ) );
        if ( !oRes.second ) {
            //理论上不可能执行到这
            LOG_ERR( "A conflict occurred while inserting the account hash table, account : %s", 
                pBackUser->get_account().c_str() );
        }
    }
    {
        auto oRes = m_oUserSocketMap.insert( std::make_pair( pBackUser->get_socketid(), pBackUser ) );
        if ( !oRes.second ) {
            //理论上不可能执行到这
            LOG_ERR( "A conflict occurred while inserting the socket hash table, socket id : %s", 
                pBackUser->get_socketid() );
        }
    }
}

//更新用户的SocketID
void UserMgr::update_socket_id( Edc::User& oUser, uint64_t ullNewSocketID ) noexcept {
    LOG_INFO( "%s | change user socket id : %lu -> %lu", 
            oUser.debug_info().c_str(), oUser.get_socketid(), ullNewSocketID );
    // 先尝试移除旧的SocketID
    m_oUserSocketMap.erase( oUser.get_socketid() );
    // 更新用户的SocketID
    oUser.set_socketid( ullNewSocketID );
    // 若SocketID不为0则在SocketID表上建立新的映射
    if ( ullNewSocketID  ) {
        auto oRes = m_oUserSocketMap.insert( std::make_pair( ullNewSocketID, &oUser ) );
        if ( oRes.second ) {
            LOG_ERR( "%s | Failed to create SocketID mapping, socket id : %lu ", 
                oUser.debug_info().c_str(), ullNewSocketID );
        }
    }
}

void UserMgr::erase_socket_id( uint64_t ullSocketID ) noexcept {
    m_oUserSocketMap.erase( ullSocketID );
}

void UserMgr::erase_user( uint64_t ullUserID ) noexcept {
    Edc::User* pUser = get_user_by_id( ullUserID );
    if ( !pUser ) {
        LOG_ERR( "User object not found, user id : %lu", ullUserID );
        return ;
    }
    //同步删除账号表和SocketID表
    m_oUserSocketMap.erase( pUser->get_socketid() );
    m_oUserAccountMap.erase( pUser->get_account() );
    //最后删除主表
    m_oUserMap.erase( ullUserID );
}

void UserMgr::erase_user( const std::string& account ) noexcept {
    Edc::User* pUser = get_user_by_account( account );
    if ( pUser ) {
        erase_user( pUser->get_userid() );
    }
}

}
