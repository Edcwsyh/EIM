/*
    > File Name: GlobalUserMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月11日 星期五 16时55分20秒
*/

#include "GlobalUserMgr.hpp"
#include "database/GlobalDBMgr.hpp"
#include "exception/LogException.hpp"
#include "log/LogMgr.hpp"
#include "user/GlobalUser.hpp"
#include <memory>
#include <utility>

namespace EIM {

void GlobalUserMgr::init() {
    m_oUserSocketMap.clear();
    m_oUserAccountMap.clear();
    m_oUserMap.clear();
    GlobalDBMgr::instance().query_all_user();
}

void GlobalUserMgr::build_base( const GlobalDBMgr::PBUserList& oPBUserList ) {
    for ( auto& oUser : oPBUserList ) {
        auto pUser = std::make_unique<GlobalUser>();
        pUser->from_protocol_user( oUser );
        auto oInsertRes = m_oUserMap.emplace( pUser->get_userid(), std::move( pUser ) );
        if ( !oInsertRes.second ) {
            LOG_ERR( "A conflict occurred while building a hash table, user id : %lu, insert : %s, exits : %s", 
                oUser.userid(), oUser.ShortDebugString().c_str(), 
                oInsertRes.first->second->debug_info().c_str() 
            );
        }
    }
}

void GlobalUserMgr::build_account_and_socket() {
    for( auto& [ ullUserID, pUser ] : m_oUserMap ) {
        GlobalUser* pGlobalUser = dynamic_cast<GlobalUser*>( pUser.get() );
        if ( !pGlobalUser ) {
            LOG_ERR( "Pointer in user table is null!, user id : %llu", ullUserID );
            continue;
        }
        auto oAccountRes = 
            m_oUserAccountMap.insert( std::make_pair( pGlobalUser->get_account(), pGlobalUser ) );
        if ( !oAccountRes.second ) {
            LOG_ERR( "A conflict occurred while inserting the account hash table, account : %llu", 
                pGlobalUser->get_account().c_str() );
        }
        if ( pGlobalUser->get_socket_id() ) {
            auto oSocketRes = 
                m_oUserSocketMap.insert( std::make_pair( pGlobalUser->get_socket_id(), pGlobalUser ) );
            if ( !oSocketRes.second ) {
                LOG_ERR( "A conflict occurred while inserting the socket hash table, socket id : %llu", 
                    pGlobalUser->get_socket_id() );
            }
        }
    }
}

void GlobalUserMgr::insert_user( std::unique_ptr<GlobalUser> pUser ) noexcept {
    //先插入base表再插入账号表
    GlobalUser* pBackUser = pUser.get(); //提取原始指针
    try {
        add_base_user( std::move( pUser ) );
    } catch ( Edc::BaseException& e ) {
        __LOG_ERR( "Framework error : %s", 
            e.get_file().c_str(), e.get_func().c_str(), e.get_line(),  e.what() );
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
        } else {
            LOG_INFO( "Insert user to Account map , key : %s, user : %s", 
                pBackUser->get_account().c_str(), pBackUser->debug_info().c_str() );
        }
    }
    {
        auto oRes = m_oUserSocketMap.insert( std::make_pair( pBackUser->get_socket_id(), pBackUser ) );
        if ( !oRes.second ) {
            //理论上不可能执行到这
            LOG_ERR( "A conflict occurred while inserting the socket hash table, socket id : %s", 
                pBackUser->get_socket_id() );
        } else {
            LOG_INFO( "Insert user to Account map , key : %s, user : %s", 
                pBackUser->get_account().c_str(), pBackUser->debug_info().c_str() );
        }
    }
}

//更新用户的SocketID
void GlobalUserMgr::update_socket_id( GlobalUser& oUser, uint64_t ullNewSocketID ) noexcept {
    LOG_INFO( "%s | change user socket id : %lu -> %lu", 
            oUser.debug_info().c_str(), oUser.get_socket_id(), ullNewSocketID );
    // 先尝试移除旧的SocketID
    m_oUserSocketMap.erase( oUser.get_socket_id() );
    // 更新用户的SocketID
    oUser.set_socket_id( ullNewSocketID );
    // 若SocketID不为0则在SocketID表上建立新的映射
    if ( ullNewSocketID  ) {
        auto oRes = m_oUserSocketMap.insert( std::make_pair( ullNewSocketID, &oUser ) );
        if ( !oRes.second ) {
            LOG_ERR( "%s | Failed to create SocketID mapping, socket id : %lu ", 
                oUser.debug_info().c_str(), ullNewSocketID );
        }
    }
}

void GlobalUserMgr::erase_socket_id( uint64_t ullSocketID ) noexcept {
    GlobalUser* pUser = get_user_by_socketid( ullSocketID );
    if ( !pUser ) {
        LOG_ERR( "User not found, socketid : %lu", ullSocketID );
        return;
    }
    pUser->set_socket_id( 0 );
    m_oUserSocketMap.erase( ullSocketID );
}

void GlobalUserMgr::erase_user( uint64_t ullUserID ) noexcept {
    GlobalUser* pUser = get_user_by_id( ullUserID );
    if ( !pUser ) {
        LOG_ERR( "User object not found, user id : %lu", ullUserID );
        return ;
    }
    //同步删除账号表和SocketID表
    m_oUserSocketMap.erase( pUser->get_socket_id() );
    m_oUserAccountMap.erase( pUser->get_account() );
    //最后删除主表
    m_oUserMap.erase( ullUserID );
}

void GlobalUserMgr::erase_user( const std::string& account ) noexcept {
    GlobalUser* pUser = get_user_by_account( account );
    if ( pUser ) {
        erase_user( pUser->get_userid() );
    }
}

std::vector<const GlobalUser*> GlobalUserMgr::find_form_username( const char* username ) const noexcept
{
    std::vector<const GlobalUser*> oUserVec;
    for ( auto& [_, pUser]: m_oUserAccountMap ) {
        const std::string& oUsername = pUser->get_username();
        if ( oUsername.find(username) != oUsername.npos ) {
            // 该用户包含搜索的字符串
            oUserVec.push_back( pUser );
        }
    }
    return oUserVec;
}

}
