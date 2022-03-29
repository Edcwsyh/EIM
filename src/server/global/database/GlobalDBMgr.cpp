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
#include "ss_database.pb.h"
#include "ss_enum.pb.h"
#include "user/GlobalUser.hpp"
#include "user/GlobalUserMgr.hpp"
#include "BaseMsgMgr.hpp"
#include <algorithm>
#include <memory>
#include <type_traits>

namespace EIM {

void GlobalDBMgr::query_all_user() noexcept {
    ss::SSQueryAllUserReq oSSReq;
    Singleton<Edc::BaseMsgMgr>::instance().send_request( m_ullSocketID, ss::SS_QUERY_ALL_USER_REQ, 0, oSSReq );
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
    Singleton<Edc::BaseMsgMgr>::instance().send_request( m_ullSocketID, ss::SS_ADD_USER_REQ, uSeqID, oSSReq );
}
    
void GlobalDBMgr::handle_create_user_res( const ss::SSAddUserRes& oSSRes ) {
    // 若database进程发生错误
    auto oPBUser = oSSRes.userinfo();
    if ( oSSRes.retcode() ) {
        LOG_ERR( "An error occurred when adding a user, error code : %d", oSSRes.retcode() );
        return;
    }
    auto pUser = std::make_unique<GlobalUser>();
    pUser->from_protocol_user( oPBUser );
    GlobalUserMgr::instance().insert_user( std::move( pUser ) );
}

void GlobalDBMgr::handle_query_user_res( const ss::SSQueryAllUserRes& oSSRes ) {
    // 若database进程发生错误
    if ( oSSRes.retcode() ) {
        throw EdcTerminationException ( 
            -1, "An error occurred when adding a user, error code : %d", oSSRes.retcode() );
    }
    // 初始化用户管理器
    GlobalUserMgr::instance().build_base( oSSRes.userlist() );
    GlobalUserMgr::instance().build_account_and_socket();
}

void GlobalDBMgr::init_data_from_database() {
    GlobalUserMgr::instance().init(); //拉取数据库用户数据
}


}
