/*
    > File Name: LoginMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月11日 星期一 14时25分46秒
*/

#include "LoginMgr.hpp"
#include "User.hpp"
#include "UserMgr.hpp"
#include "ExceptionTools.h"
#include "log/LogMgr.hpp"
#include "ss_database.pb.h"
#include "ss_login.pb.h"
#include "ss_enum.pb.h"
#include "ServiceMsgMgr.h"
#include "ServiceDBMgr.hpp"
#include <algorithm>
#include <memory>
#include "LoginActuator.hpp"

namespace Service {

void LoginMgr::init() {
    auto& oActuator = LoginActuator::instance();
    oActuator.register_message( ss::SS_LOGIN_REQ, std::make_unique<ss::SSLoginReq>() );
    oActuator.register_message( ss::SS_QUERY_SINGLE_USER_RES, std::make_unique<ss::SSQuerySingleUserRes>() );
}

//处理登录请求
void LoginMgr::hanle_login_req( uint64_t ullSocketID, uint64_t uSeqID, const ss::SSLoginReq& oReq ) {
    ss::SSLoginRes oRes;
    int iRetCode = 0;
    exception_hanle( 
        iRetCode, 
        proc_login_req( oReq, oRes )
    );
    oRes.set_error( iRetCode );
    if ( oRes.error() ) {
        oMsgMgr.send_message( ullSocketID, ss::SS_LOGIN_RES, uSeqID, oRes );
    }
}

//登录请求实体
int LoginMgr::proc_login_req( const ss::SSLoginReq& oReq, ss::SSLoginRes& oRes ) {
    //检测UserMgr是否已存在该用户
    if ( UserMgr::instance().get_user_by_id( oReq.userid() ) ) {
        LOG_ERR( "The user has logged in, user id : %lu", oReq.userid() );
        return -1;
    }
    // 从数据库拉取用户数据
    ServiceDBMgr::instance().query_user( oReq.userid() );
    return 0;
}


// 处理查询用户结果
void LoginMgr::handle_query_user( uint64_t ullSocketID, uint64_t uSeqID, ss::SSQuerySingleUserRes& oReq ) {
    ss::SSLoginRes oRes;
    oRes.set_error( oReq.error() );
    if ( oReq.error() ) {
        LOG_ERR( "The Database process has an error, socket id : %lu, error code : %d", 
            ullSocketID, oReq.error() );
    }
    {
        //新增用户到UserMap
        auto pUser = std::make_unique<User>();
        pUser->from_protocol_user( oReq.user() );
        UserMgr::instance().insert_user( std::move( pUser ) );
        oRes.set_allocated_userinfo( oReq.release_user() );
    }
    oMsgMgr.send_message( ullSocketID, ss::SS_LOGIN_RES, uSeqID, oRes );
}

}
