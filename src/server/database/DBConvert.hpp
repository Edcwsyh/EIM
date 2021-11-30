/*
    > File Name: DBConvert.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月27日 星期六 14时29分50秒
*/

#ifndef __DBCONVERT_EDC__
#define __DBCONVERT_EDC__

#include "DBConfMgr.hpp"
#include <mysql++/connection.h>
#include <mysql++/mysql++.h>
#include <string_view>
#include <vector>

namespace EIMStruct {
    class User;
    class Group;
}

namespace database{

class User;

class DBConvert{
//SQL statements
private:
    constexpr static std::string_view SQL_QUERY_ALL_USER = "select * from User"; //查询所有用户
    constexpr static std::string_view SQL_QUERY_ALL_GROUP = "select * from Group"; //查询所有群组
    constexpr static std::string_view SQL_QUERY_USER_DATA = "select * from UserData where ID = %u"; //查询用户数据
//Member Variables
private:
    std::string m_configFile;
    mysqlpp::Connection m_connector;
    DBConfMgr m_dbConfMgr;
    
//Static Member Variables
private:
    constexpr static std::string_view FILE_CONFIGURE = "config";
    
//Member Function
private:
    DBConvert( std::string_view confFile );
public:
    DBConvert() = delete;
    ~DBConvert();

    DBConvert& operator=( DBConvert& ) = delete;
    DBConvert& operator=( DBConvert&& ) = delete;

    DBConvert& instance() noexcept;

    //获取所有用户数据
    std::vector<EIMStruct::User> get_all_user();
    
    /**
     * @description get_chat_info 获取聊天数据
     *
     * @param key 聊天的数据的键值，私聊为两用户的组合键，群聊为群聊ID
     *
     * @return 
     */
    EIMStruct::ChatInfo& get_chat_info( uint64_t key );
//Static Member Function
public:
    
};

inline DBConvert& DBConvert::instance() noexcept {
    // C++11后保证 static是线程安全的
    static DBConvert dbConvert( FILE_CONFIGURE );
    return dbConvert;
}

}
#endif
