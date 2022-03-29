/*
    > File Name: DBMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月24日 星期四 17时53分55秒
*/

#include "DBMgr.hpp"
#include "DBConfMgr.hpp"
#include "base/Singleton.hpp"
#include "log/LogMgr.hpp"
#include "ss_database.pb.h"
#include "ss_enum.pb.h"
#include "framework/BaseMsgMgr.hpp"
#include "DBConvert.hpp"

namespace DB {

//查询请求
void DBMgr::handle_query_all_user_req( uint64_t ullSocketID, const baseproto::DataHead& oSSHead, const ss::SSQueryAllUserReq& oSSReq )
{
    ss::SSQueryAllUserRes oSSRes;
    int iRet = proc_query_user( oSSReq, oSSRes );
    oSSRes.set_retcode( iRet );
    Edc::Singleton<Edc::BaseMsgMgr>::instance().send_message( 
            ullSocketID, ss::SS_QUERY_ALL_USER_REQ, oSSHead.seqid(), oSSRes );
}

int DBMgr::proc_query_user( const ss::SSQueryAllUserReq& oSSReq, ss::SSQueryAllUserRes& oSSRes ) {
    auto pPBUserList = oSSRes.mutable_userlist();
    if ( !pPBUserList ) {
        LOG_ERR( "Protocol exception" );
        return -1;
    }
    //return DBConvert::instance().get_all_user( *pPBUserList );
    return 0;
}

//保存请求
void DBMgr::handle_save_user_req( uint64_t ullSocketID, const baseproto::DataHead& oSSHead, const ss::SSSaveUserReq& oSSReq )
{
    ss::SSSaveUserRes oSSRes;
    int iRet = proc_save_user( oSSReq, oSSRes );
    oSSRes.set_retcode( iRet );
    Edc::Singleton<Edc::BaseMsgMgr>::instance().send_message( 
            ullSocketID, ss::SS_SAVE_USER_RES, oSSHead.seqid(), oSSRes );
}

//保存实体函数
int DBMgr::proc_save_user( const ss::SSSaveUserReq& oSSReq, ss::SSSaveUserRes& oSSRes ) {
    //return DBConvert::instance().save_user( oSSReq.userlist() );
    return 0;
}

// 新增请求
void DBMgr::handle_add_user_req( uint64_t ullSocketID, const baseproto::DataHead& oSSHead, const ss::SSAddUserReq& oSSReq )
{
    ss::SSAddUserRes oSSRes;
    int iRet = proc_add_user( oSSReq, oSSRes );
    oSSRes.set_retcode( iRet );
    Edc::Singleton<Edc::BaseMsgMgr>::instance().send_message( 
            ullSocketID, ss::SS_SAVE_USER_RES, oSSHead.seqid(), oSSRes );
}

//新增实体函数
int DBMgr::proc_add_user( const ss::SSAddUserReq& oSSReq, ss::SSAddUserRes& oSSRes ) {
    return DBConvert::instance().insert_user( oSSReq.userinfo() );
}

}
