/*
    > File Name: FriendActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月13日 星期三 14时05分56秒
*/

#include "FriendActuator.hpp"
#include "ServiceDispenser.hpp"
#include "FriendMgr.hpp"
#include "UserMgr.hpp"
#include "cs_enum.pb.h"
#include "cs_friend.pb.h"
#include "log/LogMgr.hpp"
#include "ss_enum.pb.h"
#include "ss_server.pb.h"

namespace Service {

FriendActuator::FriendActuator() : Edc::BaseActuator( ServiceDispenser::instance(), "FriendActuator" ) {  }

void FriendActuator::init() {
    FriendMgr::instance().init();
}

void FriendActuator::handle_client_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID )
{
    User* pUser = UserMgr::instance().get_user_by_socketid( ullSocketID );
    if ( !pUser ) {
        LOG_ERR( "User not found, socket id : %lu", ullSocketID );
        return;
    }
    switch ( uMessageID ) {
        case cs::CS_ADD_FRIREND_REQ :
            FriendMgr::instance().handle_add_friend( *pUser, uSeqID, (cs::CSAddFriendReq&)oCSReq );
            break;
        case cs::CS_QUERY_USER_NAME_REQ :
            FriendMgr::instance().handle_search_user( *pUser, uSeqID, (cs::CSQueryUserNameReq&)oCSReq );
            break;
        case cs::CS_REGISTER_REQ :
            FriendMgr::instance().handle_respon_add_friend( *pUser, uSeqID, (cs::CSResponAddReq&)oCSReq );
            break;
        case cs::CS_DEL_FRIEND_REQ :
            FriendMgr::instance().hanle_del_friend_req( *pUser, uSeqID, (cs::CSDelFriendReq&)oCSReq );
            break;
        case cs::CS_RESPOND_ADD_REQ :
            FriendMgr::instance().handle_respon_add_friend( *pUser, uSeqID, (cs::CSResponAddReq&)oCSReq );
            break;
        case cs::CS_MODIFY_USER_INFO_REQ:
            FriendMgr::instance().handle_modify_userinfo( *pUser, uSeqID, (cs::CSModifyUserInfoReq&)oCSReq );
            break;
        default : 
            LOG_ERR( "[%s] : Message ids are not supported, message id : %u", m_strName.c_str(), uMessageID );
            break;
    }
}

void FriendActuator::handle_server_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID )
{
    User* pUser = UserMgr::instance().get_user_by_socketid( ullSocketID );
    if ( !pUser ) {
        LOG_ERR( "User not found, socket id : %lu", ullSocketID );
        return;
    }
    switch ( uMessageID ) {
        case ss::SS_QUERY_USER_NAME_RES:
            FriendMgr::instance().hanle_search_user_res( *pUser, uSeqID, (ss::SSQueryUserNameRes&)oCSReq );
            break;
        case ss::SS_SYNC_USER_DATA_RES:
            FriendMgr::instance().hanle_sync_user_data_result( *pUser, uSeqID, (ss::SSSycnUserDataRes&)oCSReq );
            break;
        default : 
            LOG_ERR( "[%s] : Message ids are not supported, message id : %u", m_strName.c_str(), uMessageID );
            break;
    }
}

}
