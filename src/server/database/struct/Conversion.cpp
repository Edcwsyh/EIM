/*
    > File Name: Conversion.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月25日 星期五 15时31分29秒
*/

#include "base/Singleton.hpp"
#include "base_user_message.pb.h"
#include "log/LogMgr.hpp"
#include "ss_database.pb.h"
#include <algorithm>
#define EXPAND_MY_SSQLS_STATICS

#include "DBUser.h"
#include "DBSystemInfo.h"
#include "base_user.pb.h"
#include "exception/LogException.hpp"
#include "tools/Buffer/BufferTools.hpp"

namespace DB {

void DBUser::to_protobuf( baseproto::UserInfo& oPBUser ) {
    to_base_protobuf( oPBUser );
    oPBUser.set_username( name );
    refresh_tmp_data(); //刷新临时数据
    auto pBinData = oPBUser.mutable_bindata();
    auto pMsgBinData = oPBUser.mutable_msgbindata();
    if ( !(pBinData && pMsgBinData) ) {
        throw EdcLogException( -1, "Protobuf exception!" );
    }
    std::string buffer;
    binData.to_string( buffer );
    pBinData->ParseFromString( buffer );
    msgBinData.to_string( buffer );
    pMsgBinData->ParseFromString( buffer );
    msgBinData = mysqlpp::sql_blob(); //清空临时数据
    LOG_INFO( "%s | User bin data : %s", account.c_str(), pBinData->ShortDebugString().c_str() );
    LOG_INFO( "%s | User tmp bin data : %s", account.c_str(), pMsgBinData->ShortDebugString().c_str() );
}

void DBUser::to_base_protobuf( baseproto::UserInfo& oPBUser ) const {
    oPBUser.set_userid( ID );
    oPBUser.set_account( account );
    oPBUser.set_passowrd( password );
    oPBUser.set_username( name );
    oPBUser.set_gender( (uint8_t)gender );
    oPBUser.set_birthday( birthday );
}

void DBUser::from_protobuf( const baseproto::UserInfo& oPBUser ) {
    // 只有有效值才会进行修改
    if ( oPBUser.userid() ) {
        ID = oPBUser.userid();
    }
    if ( !oPBUser.account().empty() ) {
        account = oPBUser.account();
    }
    if ( !oPBUser.account().empty() ) {
        name = oPBUser.username();
    }
    if ( !oPBUser.passowrd().empty() ) {
        password = oPBUser.passowrd();
    }
    if ( oPBUser.gender() ) {
        gender = oPBUser.gender();
    }
    if ( oPBUser.birthday() ) {
        birthday = oPBUser.birthday();
    }
    if ( oPBUser.has_bindata() ) {
        binData = oPBUser.bindata().SerializeAsString();
    }
    if ( oPBUser.has_msgbindata() ) {
        msgBinData = oPBUser.msgbindata().SerializeAsString();
    }
}

void DBUser::refresh_tmp_data() {
    if ( !m_oTmpMessageList.messagelist_size() ) {
        LOG_INFO( "The temporary message is empty and no action is required" );
        return;
    }
    baseproto::MsgBinData oTmpData;
    baseproto::UserBinData oBinData;
    std::string buffer;
    // 先反序列化数据
    binData.to_string( buffer );
    oBinData.ParseFromString( buffer );
    msgBinData.to_string( buffer );
    oTmpData.ParseFromString( buffer );

    for ( auto& oMsg : m_oTmpMessageList.messagelist() ) {
        baseproto::UserMessage* pMsg = nullptr;
        pMsg = is_persistent_msg( oMsg ) ? 
            oBinData.add_persistentmsg() : oTmpData.add_messagelist();
        if ( !pMsg ) {
            LOG_ERR( "protobuf exception" );
            continue;
        }
        *pMsg = std::move( oMsg );
        if ( is_persistent_msg( *pMsg ) ) {
            pMsg->set_msgidx( oBinData.persistentmsg_size() - 1 );
        }
    }

    LOG_INFO( "%s | Old bin data : %s, old tmp data : %s", 
        account.c_str(), oBinData.ShortDebugString().c_str(), oTmpData.ShortDebugString().c_str() );
    m_oTmpMessageList.Clear();
    msgBinData = std::move( oTmpData.SerializeAsString() );
    binData = std::move( oBinData.SerializeAsString() );
    LOG_INFO( "%s | New bin data : %s, old tmp data : %s", 
        account.c_str(), oBinData.ShortDebugString().c_str(), oTmpData.ShortDebugString().c_str() );
    // 重新序列化到binData之中
}

bool DBUser::is_persistent_msg( const baseproto::UserMessage& msg ) {
    switch( msg.messagetype() ) {
        case baseproto::UserMessage::USER_MSG_ADD_FRIEND_REQ:
        case baseproto::UserMessage::USER_MSG_JOIN_GROUP:
            return true;
    }
    return false;
}

}
