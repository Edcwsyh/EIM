/*
    > File Name: User.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月21日 星期一 11时34分25秒
*/

#include "User.hpp"
#include "base_user.pb.h"
#include "log/LogMgr.hpp"
#include "exception/LogException.hpp"
#include <cstdio>

namespace Service {

using baseproto::UserInfo;


User::User( uint32_t ID, std::string_view account, std::string_view name, std::string_view password, 
          uint32_t gender, uint64_t birthday  ) : BaseUser( ID )
{
    m_sAccount = account;
    m_sName = name;
    m_sPassword = password;
    m_bGender = gender;
    m_ullBirthday = birthday;
}

void User::to_protocol_user( baseproto::UserInfo& oCSUser ) const {
    to_base_protobuf( oCSUser );
    oCSUser.set_username( m_sName );
    oCSUser.set_passowrd( m_sPassword );
    oCSUser.set_birthday( m_ullBirthday );
    oCSUser.set_state( m_ullSocketID ? UserInfo::USER_STATE_ONLINE : UserInfo::USER_STATE_OFFINE );
    auto* pBinData = oCSUser.mutable_bindata();
    if ( !pBinData ) {
        throw EdcLogException( -1, "Protocol exception!" );
    }
    for ( uint64_t ullFriendID : m_oFriendList ) {
        pBinData->add_friendlist( ullFriendID );
    }
}

void User::to_protocol_and_msg( baseproto::UserInfo& oCSUser ) const {
    to_protocol_user( oCSUser );
    auto pBinData = oCSUser.release_bindata();
    auto pMessageList = pBinData->mutable_persistentmsg();
    if ( !pMessageList ) {
        throw EdcLogException( -1, "Protocol exception!" );
    }
    uint32_t uIdx = 0; //重新计算消息索引
    for( auto& [_, oMessage]: m_oMessageMap ) {
        auto pMsg = pBinData->add_persistentmsg();
        if ( !pMsg  ) {
            LOG_ERR( "Protobuf exception" );
            continue;
        }
        *pMsg = oMessage;
        pMsg->set_msgidx( uIdx++ );
    }
    oCSUser.set_allocated_bindata( pBinData );
}

//只转换基本的信息
void User::to_base_protobuf( baseproto::UserInfo& oPBUser ) const {
    oPBUser.set_userid( m_ullUserID );
    oPBUser.set_account( m_sAccount );
    oPBUser.set_gender( m_bGender );
    oPBUser.set_username( m_sName );
}

void User::from_protocol_user( const baseproto::UserInfo& oCSUser ) noexcept {
    m_ullUserID = oCSUser.userid();
    m_sAccount = oCSUser.account();
    m_sName = oCSUser.username();
    m_sPassword = oCSUser.passowrd();
    m_bGender = oCSUser.gender();
    m_ullBirthday = oCSUser.birthday();
    for ( uint64_t ullFriendID : oCSUser.bindata().friendlist() ) {
        if ( !add_friend( ullFriendID ) ) {
            LOG_ERR( "%s | Failed to convert user structure. Friend ids conflict, confilict id : %lu", 
            oCSUser.ShortDebugString().c_str(), ullFriendID );
        }
    }
    // 保存持久消息
    for ( auto& oMessage : oCSUser.bindata().persistentmsg() ) {
        m_oMessageMap.insert( std::make_pair( oMessage.msgidx(), oMessage ) );
    }
}

std::string User::debug_info() const noexcept {
    std::string sDebugInfo;
    char buffer[BUFSIZ];
    snprintf( buffer, BUFSIZ, 
        "User : id : %lu, account : %s, name : %s, password : %s, gender : %u, birthday : %s", 
        m_ullUserID, m_sAccount.c_str(), m_sName.c_str(), m_sPassword.c_str(), m_bGender, 
        Edc::TimeTools::instance()._strfmttime( m_ullBirthday )
    );
    return buffer;
}

bool User::verify_friend_request( uint32_t msgIdx, uint64_t ullUserID ) {
    auto oTarget = m_oMessageMap.find( msgIdx );
    if ( oTarget == m_oMessageMap.end() ) {
        LOG_DBG( "%s Not verify info, msg idx : %u, userid : %u", 
            debug_info().c_str(), msgIdx, ullUserID );
        return false;
    }
    if ( oTarget->second.source() != ullUserID ) {
        LOG_ERR( "%s | User ids do not match, userid : %lu and %lu", 
            debug_info().c_str(), oTarget->second.source(), ullUserID );
        return false;
    }
    m_oMessageMap.erase( msgIdx );
    return true;
}

}
