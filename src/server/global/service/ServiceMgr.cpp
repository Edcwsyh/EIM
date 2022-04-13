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

namespace EIM {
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
    GlobalUser* pUser = GlobalUserMgr::instance().get_user_by_account( oReq.username() );
    if ( !pUser ) {
        return GlobalUserError::ENM_NOT_FOUND_USER;
    } else {
        baseproto::UserInfo* pPBUser = oRes.add_userlist();
        if ( !pPBUser ) {
            LOG_ERR( "protobuf exception!" );
            return -1;
        }
        pUser->to_protocol_user( *pPBUser );
    }
    return 0;
}

}
