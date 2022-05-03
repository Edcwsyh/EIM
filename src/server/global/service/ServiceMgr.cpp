/*
    > File Name: ServiceMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月09日 星期六 14时35分42秒
*/

#include "ServiceMgr.hpp"
#include "log/LogMgr.hpp"
#include "ss_database.pb.h"
#include "user/GlobalUser.hpp"
#include "user/GlobalUserMgr.hpp"
#include "ExceptionTools.h"
#include "framework/GlobalMsgMgr.hpp"
#include "ss_enum.pb.h"
#include "server/ServerActuator.hpp"
#include <memory>

namespace EIM {

void ServiceMgr::init() {
    auto& oActuator = ServerActuator::instance();
    oActuator.register_message( ss::SS_QUERY_USER_NAME_REQ, std::make_unique<ss::SSQueryUserNameReq>() );
}
    
void ServiceMgr::handle_query_user_name( uint64_t ullSocketID, uint64_t uSeqID, const ss::SSQueryUserNameReq& oReq ) 
{
    ss::SSQueryUserNameRes oRes;
    int iRetCode = 0;
    exception_hanle( 
        iRetCode, 
        proc_query_user_name( oReq, oRes )
    );
    oRes.set_error( iRetCode );
    GlobalMsgMgr::instance().send_message( ullSocketID, ss::SS_QUERY_USER_NAME_RES, uSeqID, oRes );
}


int ServiceMgr::proc_query_user_name( const ss::SSQueryUserNameReq& oReq, ss::SSQueryUserNameRes& oRes ) {
    //找出符合条件的用户
    auto oUserVec = GlobalUserMgr::instance().find_form_username( oReq.username().c_str() );
    for ( auto pUser : oUserVec ) {
        auto pPBUser = oRes.add_userlist();
        if ( !pPBUser ) {
            LOG_ERR( "Protobuf exception" );
            continue;
        }
        // 只返回用户ID、账号、姓名
        pPBUser->set_userid( pUser->get_userid() );
        pPBUser->set_account( pUser->get_account() );
        pPBUser->set_username( pUser->get_username() );
    }
    return 0;
}

}
