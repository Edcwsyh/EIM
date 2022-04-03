/*
    > File Name: Conversion.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月25日 星期五 15时31分29秒
*/

#include "base/Singleton.hpp"
#define EXPAND_MY_SSQLS_STATICS

#include "DBUser.h"
#include "base_user.pb.h"
#include "exception/LogException.hpp"
#include "tools/Buffer/BufferTools.hpp"

namespace DB {

void DBUser::to_protobuf( baseproto::UserInfo& oPBUser ) const {
    oPBUser.set_userid( ID );
    oPBUser.set_account( account );
    oPBUser.set_username( name );
    oPBUser.set_passowrd( password );
    oPBUser.set_gender( (uint8_t)gender );
    oPBUser.set_birthday( birthday );
    auto pBinData = oPBUser.mutable_bindata();
    if ( !pBinData ) {
        throw EdcLogException( -1, "Protobuf exception!" );
    }
    std::string& buffer = Edc::Singleton<Edc::SingleBufferTools<std::string>>::instance().get_buffer();
    binData.to_string( buffer );
    oPBUser.ParseFromString( buffer );
}

void DBUser::from_protobuf( const baseproto::UserInfo& oPBUser ) {
    ID = oPBUser.userid();
    account = oPBUser.account();
    name = oPBUser.username();
    password = oPBUser.passowrd();
    gender = oPBUser.gender();
    birthday = oPBUser.birthday();
    binData = oPBUser.bindata().SerializeAsString();
}

}
