/*
    > File Name: DBUser.h
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月25日 星期五 15时16分26秒
*/

#ifndef __DBUSER_EDC__
#define __DBUSER_EDC__

#include "ssqls_header_support.h"
#include "base_user.pb.h"
#include <functional>

namespace DB {

// User Table
sql_create_6(
    User, 1, 6, 
    mysqlpp::sql_bigint_unsigned,   ID, 
    mysqlpp::sql_varchar,           account, 
    mysqlpp::sql_varchar,           name, 
    mysqlpp::sql_varchar,           password, 
    mysqlpp::sql_tinyint_unsigned,  gender, 
    mysqlpp::sql_bigint_unsigned,   birthday
);

void db_to_proto( const User& oUser, baseproto::UserInfo& oPBUser );
User proto_to_db( const baseproto::UserInfo& oPBUser );
std::string debug_info( User& oUser );

void db_update( User& oUser, const baseproto::UserInfo& oPBUser );

}

namespace std {

template<>
class hash<DB::User> {
public:
    uint64_t operator()( const DB::User& oUser ) {
        return oUser.ID;
    }
};

}

#endif
