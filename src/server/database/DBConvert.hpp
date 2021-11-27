/*
    > File Name: DBConvert.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月27日 星期六 14时29分50秒
*/

#ifndef __DBCONVERT_EDC__
#define __DBCONVERT_EDC__

#include "User.hpp"
#include "ChatInfo.hpp"
#include <mysql++/connection.h>
#include <mysql++/mysql++.h>
#include <vector>

namespace {

class DBConvert{
//Member Variables
private:
    mysqlpp::Connection connector;
    
//Static Member Variables
private:
    
//Member Function
private:
    DBConvert();
public:
    ~DBConvert();

    DBConvert& operator=( DBConvert& ) = delete;
    DBConvert& operator=( DBConvert&& ) = delete;

    DBConvert& get_instance() noexcept;
    const DBConvert& get_instance() const noexcept;

    //获取所有用户数据
    std::vector<EIMStruct::User>& get_all_user() const;
    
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

}
#endif
