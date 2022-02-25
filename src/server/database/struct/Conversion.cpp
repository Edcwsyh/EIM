/*
    > File Name: Conversion.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月25日 星期五 15时31分29秒
*/

#include "DBUser.h"
#include "base_user.pb.h"

namespace DB {

baseproto::UserInfo db_to_proto( const User& oUser ) {
    baseproto::UserInfo oPBUser;
    oPBUser.set_userid( oUser.ID );
    oPBUser.set_account( oUser.account );
    oPBUser.set_username( oUser.name );
    oPBUser.set_passowrd( oUser.password );
    oPBUser.set_gender( (uint8_t)oUser.gender );
    oPBUser.set_birthday( oUser.birthday );
    //RVO 优化, 直接返回即可
    return oPBUser;

}

User proto_to_db( const baseproto::UserInfo& oPBUser ) {
    return User( oPBUser.userid(), oPBUser.account(), oPBUser.username(), oPBUser.passowrd(), 
            oPBUser.gender(), oPBUser.birthday() );
}

void db_update( User& oUser, const baseproto::UserInfo& oPBUser ) {
    oUser.name = oPBUser.username();
    oUser.account = oPBUser.account();
    oUser.password = oPBUser.passowrd();
    oUser.gender = oPBUser.gender();
    oUser.birthday = oPBUser.birthday();
}

}

