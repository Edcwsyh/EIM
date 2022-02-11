/*
    > File Name: GlobalUserMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月11日 星期五 16时55分20秒
*/

#include "GlobalUserMgr.hpp"
#include "user/GlobalUser.hpp"
#include <utility>

namespace EIM {

void GlobalUserMgr::init() {
    build_base();
    build_account_and_socket();
}

void GlobalUserMgr::build_base() {
    //TODO 从数据库中读取用户数据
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
            LOG_ERR( "A conflict occurred while inserting the account hash table, account : %s", 
                pGlobalUser->get_account().c_str() );
        }
        auto oSocketRes = 
            m_oUserSocketMap.insert( std::make_pair( pGlobalUser->get_socket_id(), pGlobalUser ) );
        if ( !oSocketRes.second ) {
            LOG_ERR( "A conflict occurred while inserting the socket hash table, socket id : %s", 
                pGlobalUser->get_socket_id() );
        }
    }
}

void GlobalUserMgr::insert_user( std::unique_ptr<GlobalUser> pUser ) noexcept {
    //先插入base表再插入账号表
    GlobalUser* pBackUser = pUser.get(); //提前原始指针
    try {
        add_base_user( std::move( pUser ) );
    } catch ( Edc::BaseException& e ) {
        LOG_ERR( "Framework error : %s", e.what() );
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
        auto oRes = m_oUserSocketMap.insert( std::make_pair( pBackUser->get_socket_id(), pBackUser ) );
        if ( !oRes.second ) {
            //理论上不可能执行到这
            LOG_ERR( "A conflict occurred while inserting the socket hash table, socket id : %s", 
                pBackUser->get_socket_id() );
        }
    }
}


}
