/*
    > File Name: DBConvert.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月29日 星期一 11时46分38秒
*/

#include "DBConvert.hpp"
#include "User.hpp"
#include "ChatInfo.hpp"
#include "EIMException.hpp"
#include <algorithm>
#include <exception>
#include <my_command.h>
#include <mysql++/exceptions.h>
#include <mysql++/query.h>
#include <mysql++/ssqls.h>
#include <utility>
#include <vector>

namespace database {

// User Table
sql_create_6(
    User, 1, 6, 
    mysqlpp::sql_int_unsigned,      ID, 
    mysqlpp::sql_int_unsigned,      account, 
    mysqlpp::sql_varchar,           name, 
    mysqlpp::sql_varchar,           password, 
    mysqlpp::sql_tinyint_unsigned,  gender, 
    mysqlpp::sql_bigint_unsigned,   birthday
);
    
DBConvert::DBConvert( std::string_view confFile ) : 
    m_configFile( confFile ), 
    m_connector( true ), 
    m_dbConfMgr( confFile ) 
{
    try {
        m_connector.connect( 
            m_dbConfMgr.get_database(), 
            m_dbConfMgr.get_host(), 
            m_dbConfMgr.get_username(), 
            m_dbConfMgr.get_password(), 
            m_dbConfMgr.get_port() 
        );
    } catch ( mysqlpp::Exception& e ) {
        throw EIMTerminationException( "database", e.what() );
    }
}

//获取所有用户数据
std::vector<EIMStruct::User> DBConvert::get_all_user() {
    mysqlpp::Query query( &m_connector );
    query << SQL_QUERY_ALL_USER;
    std::vector<User> dbUserList;
    std::vector<EIMStruct::User> userList;
    for ( auto& dbUser : dbUserList ) {
        userList.emplace_back( dbUser.ID, dbUser.account, dbUser.name, dbUser.password, dbUser.gender, dbUser.birthday );
    }
    query.storein( dbUserList );
    return std::move( userList );
}

}
