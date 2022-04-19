/*
    > File Name: DBMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月24日 星期四 17时53分55秒
*/

#include "DBMgr.hpp"
#include "DBConfMgr.hpp"
#include "base/Singleton.hpp"
#include "base_user_message.pb.h"
#include "log/LogMgr.hpp"
#include "ss_database.pb.h"
#include "ss_enum.pb.h"
#include "framework/BaseMsgMgr.hpp"
#include "DBConvert.hpp"
#include "DBActuator.hpp"
#include "SystemMgr.hpp"
#include "ExceptionTools.h"

namespace DB {

void DBMgr::init() {
    auto& oActuator = DBActuator::instance();
    oActuator.register_message( ss::SS_QUERY_ALL_USER_REQ, std::make_unique<ss::SSQueryAllUserReq>() );
    oActuator.register_message( ss::SS_UPDATE_USER_REQ, std::make_unique<ss::SSUpdateUserReq>() );
    oActuator.register_message( ss::SS_ADD_USER_REQ, std::make_unique<ss::SSAddUserReq>() );
    oActuator.register_message( ss::SS_FORWARD_REQ, std::make_unique<baseproto::UserMessage>() );
    oActuator.register_message( ss::SS_QUERY_SINGLE_USER_REQ, std::make_unique<ss::SSQuerySingleUserReq>() );
}

//查询请求
void DBMgr::handle_query_all_user_req( uint64_t ullSocketID, uint32_t uSeqID, const ss::SSQueryAllUserReq& oSSReq )
{
    ss::SSQueryAllUserRes oSSRes;
    int iRet = proc_query_user( oSSReq, oSSRes );
    oSSRes.set_error( iRet );
    Edc::Singleton<Edc::BaseMsgMgr>::instance().send_message( 
            ullSocketID, ss::SS_QUERY_ALL_USER_RES, uSeqID, oSSRes );
}

int DBMgr::proc_query_user( const ss::SSQueryAllUserReq& oSSReq, ss::SSQueryAllUserRes& oSSRes ) {
    auto pPBUserList = oSSRes.mutable_userlist();
    if ( !pPBUserList ) {
        LOG_ERR( "Protocol exception" );
        return -1;
    }
    return DBConvert::instance().get_all_user( *pPBUserList );
}

//保存请求
void DBMgr::handle_save_user_req( uint64_t ullSocketID, uint32_t uSeqID, const ss::SSUpdateUserReq& oSSReq )
{
    ss::SSUpdateUserRes oSSRes;
    int iRet = proc_save_user( oSSReq, oSSRes );
    oSSRes.set_error( iRet );
    Edc::Singleton<Edc::BaseMsgMgr>::instance().send_message( 
            ullSocketID, ss::SS_UPDATE_USER_RES, uSeqID, oSSRes );
}

//保存实体函数
int DBMgr::proc_save_user( const ss::SSUpdateUserReq& oSSReq, ss::SSUpdateUserRes& oSSRes ) {
    return DBConvert::instance().save_user( oSSReq.userlist() );
    return 0;
}

// 新增请求
void DBMgr::handle_add_user_req( uint64_t ullSocketID, uint32_t uSeqID, ss::SSAddUserReq& oSSReq )
{
    ss::SSAddUserRes oSSRes;
    int iRet = proc_add_user( oSSReq, oSSRes );
    oSSRes.set_error( iRet );
    Edc::Singleton<Edc::BaseMsgMgr>::instance().send_message( 
            ullSocketID, ss::SS_ADD_USER_RES, uSeqID, oSSRes );
}


//新增实体函数
int DBMgr::proc_add_user( ss::SSAddUserReq& oSSReq, ss::SSAddUserRes& oSSRes ) {
    auto pPBUser = oSSReq.release_userinfo();
    if ( !pPBUser ) {
        LOG_ERR( "The user object is empty!" );
        return -1;
    }
    pPBUser->set_userid( SystemMgr::instance().get_unique_user_id() );
    oSSRes.set_allocated_userinfo( pPBUser );
    oSSRes.set_socketid( oSSReq.socketid() );
    return DBConvert::instance().insert_user( *pPBUser );
}

// 查询单个用户请求
void DBMgr::handle_query_single_user( uint64_t ullSocketID, uint64_t uSeqID, const ss::SSQuerySingleUserReq& oReq ) 
{
    ss::SSQuerySingleUserRes oRes;
    int iRet = 0;
    exception_hanle(
        iRet, 
        proc_query_single_user( oReq, oRes )
    );
    oRes.set_error( iRet );
    Edc::Singleton<Edc::BaseMsgMgr>::instance().send_message( 
            ullSocketID, ss::SS_QUERY_SINGLE_USER_RES, uSeqID, oRes );
}
int DBMgr::proc_query_single_user( const ss::SSQuerySingleUserReq& oReq, ss::SSQuerySingleUserRes& oRes )
{
    auto pUser = DBConvert::instance().get_user_by_id( oReq.userid() );
    if ( !pUser ) {
        LOG_ERR( "User not found, user id : %lu", oReq.userid() );
        return -1;
    }
    auto pPBUser = oRes.mutable_user();
    if ( !pPBUser ) {
        LOG_ERR( "Protobuf exeption" );
        return -1;
    }
    pUser->to_protobuf( *pPBUser );
    return 0;
}

void DBMgr::handle_forward_req( baseproto::UserMessage& oMsg ) {
    LOG_INFO( "Handle offline message : %s", oMsg.ShortDebugString().c_str() );
    DBConvert::PBUserList oPBUserList;
    auto *pPBUser = oPBUserList.Add();
    if ( !pPBUser ) {
        LOG_ERR( "Protobuf exception" );
        return;
    }
    pPBUser->set_userid( oMsg.target() );
    auto pMsgBinData = pPBUser->mutable_msgbindata();
    if ( !pMsgBinData ) {
        LOG_ERR( "Protobuf exeption" );
        return;
    }
    auto pMsg = pMsgBinData->add_messagelist();
    if ( !pMsg ) {
        LOG_ERR( "Protobuf exception" );
        return ;
    }
    *pMsg = oMsg;
    // 调用连接器保存数据
    DBConvert::instance().save_user( oPBUserList );
}



}
