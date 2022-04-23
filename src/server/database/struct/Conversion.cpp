/*
    > File Name: Conversion.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月25日 星期五 15时31分29秒
*/

#include "base/Singleton.hpp"
#include "ss_database.pb.h"
#define EXPAND_MY_SSQLS_STATICS

#include "DBUser.h"
#include "DBSystemInfo.h"
#include "base_user.pb.h"
#include "exception/LogException.hpp"
#include "tools/Buffer/BufferTools.hpp"

namespace DB {

void DBUser::to_protobuf( baseproto::UserInfo& oPBUser ) const {
    to_base_protobuf( oPBUser );
    oPBUser.set_username( name );
    oPBUser.set_gender( (uint8_t)gender );
    oPBUser.set_birthday( birthday );
    auto pBinData = oPBUser.mutable_bindata();
    auto pMsgBinData = oPBUser.mutable_msgbindata();
    if ( !(pBinData && pMsgBinData ) ) {
        throw EdcLogException( -1, "Protobuf exception!" );
    }
    std::string& buffer = Edc::Singleton<Edc::SingleBufferTools<std::string>>::instance().get_buffer();
    binData.to_string( buffer );
    pBinData->ParseFromString( buffer );
    LOG_INFO( "%s | User bin data : %s", account.c_str(), pBinData->ShortDebugString().c_str() );
    msgBinData.to_string( buffer );
    pMsgBinData->ParseFromString( buffer ); //读取数据库中的离线消息
    pMsgBinData->MergeFrom( m_oTmpMessageList ); //读取临时离线消息
    LOG_INFO( "%s | User message data : { tmp size : %u, data : %s }", 
        account.c_str(), m_oTmpMessageList.messagelist_size(), pBinData->ShortDebugString().c_str() );
}

void DBUser::to_base_protobuf( baseproto::UserInfo& oPBUser ) const {
    oPBUser.set_userid( ID );
    oPBUser.set_account( account );
    oPBUser.set_passowrd( password );
    oPBUser.set_username( name );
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

}
