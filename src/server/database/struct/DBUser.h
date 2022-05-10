/*
    > File Name: DBUser.h
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月25日 星期五 15时16分26秒
*/

#ifndef __DBUSER_EDC__
#define __DBUSER_EDC__

#include "base_user_message.pb.h"
#include "ssqls_header_support.h"
#include "base_user.pb.h"
#include "log/LogMgr.hpp"
#include <functional>
#include <utility>

namespace DB {

// User Table
sql_create_9(
    User, 1, 9, 
    mysqlpp::sql_bigint_unsigned,   ID,         //ID
    mysqlpp::sql_varchar,           account,    //账号
    mysqlpp::sql_varchar,           name,       //用户名
    mysqlpp::sql_varchar,           password,   //密码
    mysqlpp::sql_tinyint_unsigned,  gender,     //性别
    mysqlpp::sql_bigint_unsigned,   birthday,   //生日
    mysqlpp::sql_blob,              binData,      //用户的二进制数据
    mysqlpp::sql_blob,              msgBinData,      //用户的二进制消息数据
    mysqlpp::sql_int,               version      //用户版本
);

class DBUser : public User {
//Type
public:
    
//Constant
public:
protected:
    // 用户当前版本
    // v1 : 用户数据基本编码功能，主要使用Base64
    static constexpr uint32_t CURRENT_VERSION = 1;
    
//Member Variables
protected:
    bool m_bUpdate;
    baseproto::MsgBinData m_oTmpMessageList; //临时消息队列
    
//Static Member Variables
protected:
    
//Member Function
public:
    DBUser() : User(0, "", "", "", 0, 0,mysqlpp::sql_blob(), mysqlpp::sql_blob(), CURRENT_VERSION ), m_bUpdate(false) {  }
    explicit DBUser( const DBUser& ) = default;
    explicit DBUser( const User& user ) : User( user ), m_bUpdate( true ) {  }
    explicit DBUser( DBUser&& ) = default;
    ~DBUser() = default;
    DBUser& operator=( const DBUser& ) = default;
    DBUser& operator=( DBUser&& ) = default;

    void from_protobuf( const baseproto::UserInfo& oPBUser );
    void to_protobuf( baseproto::UserInfo& oPBUser );
    void to_base_protobuf( baseproto::UserInfo& oPBUser ) const;
    std::string debug_info() const;

    bool get_update_flag() const noexcept { return m_bUpdate; };
    void set_update_flag( bool bUpdate ) noexcept { m_bUpdate = bUpdate; };

    void add_msg( baseproto::UserMessage& oMsg );
    const baseproto::MsgBinData& get_msg_data() const noexcept { return m_oTmpMessageList; }
    void clear_msg_data() noexcept { m_oTmpMessageList.Clear(); }
    // 刷新临时数据到用户的二进制数据当中
    void refresh_tmp_data();
    // 编码用户数据
    void encrypt_data();
    // 解码用户数据
    void decrypt_data();
private:
    // 判断消息是否为持久消息
    bool is_persistent_msg( const baseproto::UserMessage& msg );
//Static Member Function
public:
    
};

std::string debug_info( User& oUser );

inline void DBUser::add_msg( baseproto::UserMessage& oMsg ) {
    auto pMsg = m_oTmpMessageList.add_messagelist();
    if ( !pMsg ) {
        LOG_ERR( "Protobuf exception" );
        return;
    }
    *pMsg = std::move( oMsg );
    LOG_INFO( "%s | add offline msg to user : %s", account.c_str(), pMsg->ShortDebugString().c_str() );
}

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
