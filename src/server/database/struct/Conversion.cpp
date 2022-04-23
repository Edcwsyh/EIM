/*
    > File Name: Conversion.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月25日 星期五 15时31分29秒
*/

#include "base/Singleton.hpp"
#include "log/LogMgr.hpp"
#include "ss_database.pb.h"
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
    oPBUser.set_gender( (uint8_t)gender );
    oPBUser.set_birthday( birthday );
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
}

void DBUser::refresh_tmp_data() {
    baseproto::MsgBinData oBinData;
    std::string buffer;
    msgBinData.to_string( buffer );
    oBinData.ParseFromString( buffer );
    LOG_INFO( "%s | Old tmp data : %s", account.c_str(), oBinData.ShortDebugString().c_str() );
    oBinData.MergeFrom( m_oTmpMessageList );
    m_oTmpMessageList.Clear();
    binData = oBinData.SerializeAsString();
    LOG_INFO( "%s | New tmp data : %s", account.c_str(), oBinData.ShortDebugString().c_str() );
    // 重新序列化到binData之中
}

}
