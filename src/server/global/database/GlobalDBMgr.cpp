/*
    > File Name: GlobalDBMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月22日 星期二 19时52分32秒
*/

#include "GlobalDBMgr.hpp"
#include "base_user.pb.h"
#include "exception/EdcBaseException.hpp"
#include "log/LogMgr.hpp"
#include "network/Socket.hpp"
#include "server/ServerMgr.hpp"
#include "ss_database.pb.h"
#include "ss_enum.pb.h"
#include "user/GlobalUser.hpp"
#include "user/GlobalUserMgr.hpp"
#include "framework/GlobalMsgMgr.hpp"
#include "server/ServerActuator.hpp"
#include "server/ServerMgr.hpp"
#include "login/LoginMgr.hpp"
#include <algorithm>
#include <memory>
#include <type_traits>


namespace EIM {

void GlobalDBMgr::init() {
    auto& oActuator = ServerActuator::instance();
    oActuator.register_message( ss::SS_QUERY_ALL_USER_RES, std::make_unique<ss::SSQueryAllUserRes> () );
    oActuator.register_message( ss::SS_ADD_USER_RES, std::make_unique<ss::SSAddUserRes> () );
    oActuator.register_message( ss::SS_UPDATE_USER_NOTIFY, std::make_unique<ss::SSUpdateUserNotify> () );
}

void GlobalDBMgr::query_all_user() noexcept {
    ss::SSQueryAllUserReq oSSReq;
    GlobalMsgMgr::instance().send_request( m_ullSocketID, ss::SS_QUERY_ALL_USER_REQ, 0, oSSReq );
}

//创建用户
void GlobalDBMgr::create_user( uint64_t ullClientSocketID, uint64_t uSeqID, const baseproto::UserInfo& oPBUser ) noexcept {
    ss::SSAddUserReq oSSReq;
    baseproto::UserInfo* pPBUser = oSSReq.mutable_userinfo();
    if ( !pPBUser ) {
        LOG_ERR( "Protocol buf exception" );
        return;
    }
    oSSReq.set_socketid( ullClientSocketID );
    *pPBUser = oPBUser;;
    pPBUser->set_userid( ServerMgr::instance().get_global_user_id() ); //设置userid
    GlobalMsgMgr::instance().send_request( m_ullSocketID, ss::SS_ADD_USER_REQ, uSeqID, oSSReq );
    LOG_DBG( "Create user req : %s", oSSReq.ShortDebugString().c_str() );
}
    
void GlobalDBMgr::handle_create_user_res( uint64_t ullSeqID, const ss::SSAddUserRes& oSSRes ) {
    // 若database进程发生错误
    auto oPBUser = oSSRes.userinfo();
    if ( oSSRes.error() ) {
        LOG_ERR( "An error occurred when adding a user, error code : %d", oSSRes.error() );
    } else {
        auto pUser = std::make_unique<GlobalUser>();
        pUser->from_protocol_user( oPBUser );
        GlobalUserMgr::instance().insert_user( std::move( pUser ) );
    }
    LoginMgr::instance().proc_register_res( oSSRes.socketid(), ullSeqID, oSSRes.error() );
    LOG_DBG( "Create user res : %s", oSSRes.ShortDebugString().c_str() );
}

void GlobalDBMgr::handle_query_user_res( const ss::SSQueryAllUserRes& oSSRes ) {
    // 若database进程发生错误
    if ( oSSRes.error() ) {
        throw EdcTerminationException ( 
            -1, "An error occurred when adding a user, error code : %d", oSSRes.error() );
    }
    // 初始化用户管理器
    GlobalUserMgr::instance().build_base( oSSRes.userlist() );
    GlobalUserMgr::instance().build_account_and_socket();
    LOG_DBG( "Query all user res : %s", oSSRes.ShortDebugString().c_str() );
}

void GlobalDBMgr::init_data_from_database() {
    GlobalUserMgr::instance().init(); //拉取数据库用户数据
    ServerMgr::instance().init_system_info(); //拉取数据库系统数据
}


void GlobalDBMgr::handle_updaye_user_notify( const ss::SSUpdateUserNotify& oSSNotify ) {
    for ( auto& oPBUser : oSSNotify.userlist() ) {
        auto pUser = GlobalUserMgr::instance().get_user_by_id( oPBUser.userid() );
        if ( !pUser ) {
            LOG_ERR( "User not found!, user info : %s", oPBUser.ShortDebugString().c_str() );
            continue;
        }
        pUser->from_protocol_user( oPBUser );
    }
}

// 保存用户数据
void GlobalDBMgr::save_user_to_database( baseproto::UserInfo& oPBUser ) {
    //TODO code
}

//void GlobalDBMgr::test_database_server_connect() const {
//    Edc::Socket oTestSocket( m_uPort, get_ip() );
//    LOG_DBG( "Start test database connect, socket : %s", oTestSocket.debug_info().c_str() );
//    oTestSocket.connect();
//    LOG_DBG( "The test is successful, and the Database process service is normal!" );
//}

}
