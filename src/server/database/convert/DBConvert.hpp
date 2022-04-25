/*
    > File Name: DBConvert.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月27日 星期六 14时29分50秒
*/

#ifndef __DBCONVERT_EDC__
#define __DBCONVERT_EDC__


#include "base/Singleton.hpp"
#include "DBConfMgr.hpp"
#include "DataBaseError.h"
#include "base_user.pb.h"
#include "base_user_message.pb.h"
#include "ss_database.pb.h"
#include <mysql++/connection.h>
#include <mysql++/mysql++.h>
#include <mysql++/query.h>
#include <shared_mutex>
#include <string_view>
#include <unordered_map>
#include <vector>

//DB struct
#include "struct/DBUser.h"
#include "struct/DBSystemInfo.h"

namespace DB{


class DBConvert : public Edc::Singleton<DBConvert> {
//Type
public :
    //错误码
    enum ErrorCode {
        ERROR_CONNECT = DataBaseError::ENM_DB_CONVER_BEGIN, //连接错误 7000000
        ERROR_USER_NO_FOUND,    //未找到用户
    };

    enum TableType {
        ENM_TABLE_USER = 0, 
        ENM_TABLE_GROUP, 
        ENM_TABLE_SYS, 
        ENM_TABLE_MAX, 
    };

    typedef std::unordered_map<uint64_t, DBUser> UserMap;
    typedef ::google::protobuf::RepeatedPtrField<::baseproto::UserInfo> PBUserList;

//SQL statements
private:
    constexpr static std::string_view SQL_QUERY_ALL_USER = "select * from User"; //查询所有用户
    constexpr static std::string_view SQL_QUERY_ALL_GROUP = "select * from Group"; //查询所有群组
    constexpr static std::string_view SQL_QUERY_SYS_INFO = "select * from SystemInfo where sys_id = ";

    // 数据库相关限制
    constexpr static uint32_t MAX_UPATE_SQL_RECORD = 100; //更新语句每次最大更新记录限制
//Member Variables
private:
    mysqlpp::Connection m_connector;
    DBConfMgr m_dbConfMgr;
    mutable std::array<std::shared_mutex, ENM_TABLE_MAX> m_oMutexList; //共享锁列表
    //用户哈希表
    UserMap m_oUserMap;

    uint32_t m_ullSaveInterval;
    
//Static Member Variables
private:
    
//Member Function
private:
public:
    DBConvert();
    ~DBConvert() = default;

    DBConvert& operator=( const DBConvert& ) = delete;
    DBConvert& operator=( DBConvert&& ) = delete;

    void init();
    //构建用户表
    void init_user_table();
    //初始化系统信息
    void init_system_table();

    //获取所有用户数据
    int get_all_user( PBUserList& oPBUserList ) noexcept;
    // 通过ID查询用户, 并将用户对象转为protobuf放到oPBUser
    void get_user_by_id( uint64_t ullUserID, baseproto::UserInfo& oPBUser ) noexcept;
    //保存用户数据
    // 该函数仅保存到缓存表当中，缓存表再定时写入数据库
    int save_user( const PBUserList& oPBUserList) ;
    
    //新增一个用户
    int insert_user( const baseproto::UserInfo& oPBUser ) ;
    //生成更新的sql语句集合 该接口暂时废弃...
    //std::vector<std::string> generate_update_seq( const PBUserList& oPBUserList ) noexcept;
    //入库函数
    void save_user_to_database(); //保存用户
    void save_system_to_database(); //保存系统信息
    // 添加消息到数据库
    void add_msg_to_user( baseproto::UserMessage& oMessage );

    
//Static Member Function
public:
    
};


}
#endif
