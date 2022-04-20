/*
    > File Name: DBConvert.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月29日 星期一 11时46分38秒
*/

#include "DBConvert.hpp"
#include "DBConfMgr.hpp"
#include "base/Singleton.hpp"
#include "base_user.pb.h"
#include "log/LogMgr.hpp"
#include "exception/EdcBaseException.hpp"
#include "ss_database.pb.h"
#include "tools/TimedTask/TimedTask.hpp"
#include "ConfigMgr.hpp"
#include "SystemMgr.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <functional>
#include <list>
#include <mutex>
#include <my_command.h>
#include <mysql++/exceptions.h>
#include <mysql++/query.h>
#include <mysql++/transaction.h>
#include <shared_mutex>
#include <unordered_map>
#include <utility>
#include <vector>

namespace DB{
    
DBConvert::DBConvert() : 
    m_connector( true )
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
        throw EdcTerminationException(
            ERROR_CONNECT, "database info : %s | Connect to the database abnormal, mysqlpp exception : %s", 
            m_dbConfMgr.debug_info().c_str(), e.what()
        );
    }
    LOG_DBG( "Connect to database : %s", m_dbConfMgr.debug_info().c_str() );
}

#define oTimedTask Edc::Singleton<Edc::TimedTask>::instance()

void DBConvert::init() {
    // 读取配置的数据库保存间隔
    m_ullSaveInterval = Edc::ConfigMgr::instance().get_uvalue( "save.interval" );
    // 第一步, 初始化定时任务模块
    oTimedTask.set_listen_interval( Edc::ConfigMgr::instance().get_uvalue( "TimedTask.interval" ) );

    // 第二步, 初始化各表
    init_user_table(); //初始化用户表
    init_system_table(); //初始化系统表

    // 第三步, 开始执行定时任务
    oTimedTask.start_task();
}

void DBConvert::init_user_table() {
    mysqlpp::Query query( &m_connector );
    LOG_INFO( "Start build user map : start query all user..." );
    query << SQL_QUERY_ALL_USER;
    LOG_INFO( "Query all user fini; start build user map" );
    std::vector<User> oUserVec;
    query.storein( oUserVec );
    for ( auto &oDBUser : oUserVec ) {
        auto oInsertRes = m_oUserMap.emplace( oDBUser.ID, std::move( oDBUser ) );
        if ( !oInsertRes.second ) {
            LOG_ERR( "Error building user table,  please check database!, user id : %lu", oDBUser.ID );
            throw EdcTerminationException( -1, 
                "A conflict occurred while building a hash table!, user id : %lu", oDBUser.ID 
            );
        }
    }
    LOG_INFO( "Build user map fini, map size : %u", m_oUserMap.size() );
    //注册保存用户的定时任务
    oTimedTask.register_task( 1000, "save user", m_ullSaveInterval, std::bind( &DBConvert::save_user_to_database, this ) );
}

//初始化系统信息
void DBConvert::init_system_table() {
    mysqlpp::Query query( &m_connector );
    LOG_INFO( "Start Query system info..." );
    std::string sql_query( SQL_QUERY_SYS_INFO );
    sql_query += Edc::ConfigMgr::instance().get_value( "sys_id" );
    LOG_INFO( "exec SQL : %s", sql_query.c_str() );
    query << sql_query;
    std::vector<SystemInfo> oSystemVec;
    query.storein( oSystemVec );
    if ( oSystemVec.size() != 1 ) {
        LOG_ERR( "System info num error : %u", oSystemVec.size() );
    } else {
        auto oSystemInfo = oSystemVec.front();
        SystemMgr::instance().init( oSystemInfo.cur_user_id, oSystemInfo.cur_group_id );
        LOG_INFO( "Init system info : userid : %lu, group id : %lu", 
            oSystemInfo.cur_user_id, oSystemInfo.cur_group_id );
    }
    // 注册定时任务
    oTimedTask.register_task( 1001, "save system_info", m_ullSaveInterval, std::bind( &DBConvert::save_system_to_database, this ) );
    LOG_INFO( "Init system info fini" );
}

//获取所有用户数据
int DBConvert::get_all_user( PBUserList& oPBUserList ) noexcept {
    std::shared_lock<std::shared_mutex> oLock( m_oMutexList[ENM_TABLE_USER] );
    for ( auto &[_, oDBUser] : m_oUserMap ) {
        auto pPBUser = oPBUserList.Add();
        if ( !pPBUser ) {
            LOG_ERR( "Add to protobuf user list error, user info : %s", oDBUser.debug_info().c_str() );
            continue;
        }
        oDBUser.to_base_protobuf( *pPBUser );
    }
    return 0;
}

int DBConvert::save_user( const PBUserList& oPBUserList ) {
    LOG_INFO( "Start update user, will update user num : %u", oPBUserList.size() );
    std::unique_lock<std::shared_mutex> oLock( m_oMutexList[ENM_TABLE_USER] ); //锁定用户表
    for ( auto & oPBUser : oPBUserList ) {
        auto oTarget = m_oUserMap.find( oPBUser.userid() );
        if ( oTarget == m_oUserMap.end() ) {
            LOG_ERR( "%s | User not found, user id : %lu", 
                oPBUser.ShortDebugString().c_str(), oPBUser.userid() );
            return ERROR_USER_NO_FOUND;
        }
        DBUser& oDBUser = oTarget->second;
        //TODO 完善日志
        LOG_INFO( "Old user data : %s, new user data : %s",
               oDBUser.debug_info().c_str(), oPBUser.ShortDebugString().c_str() );
        oDBUser.from_protobuf( oPBUser );
        oDBUser.set_update_flag( true );
    }
    return 0;
}

//std::vector<std::string> DBConvert::generate_update_seq( const PBUserList& oPBUserList ) noexcept {
//    std::vector<std::string> sqlList;
//    std::stringstream idSql, nameSql, passwordSql, genderSql, birthdaySql;
//    uint32_t uCouter = 0;
//    for ( auto& oUser : oPBUserList ) {
//        idSql << oUser.userid() << ',';
//        nameSql << "where" << oUser.userid() << "then \'" << oUser.username() << '\'';
//        passwordSql << "where" << oUser.userid() << "then \'" << oUser.passowrd() << '\'';
//        genderSql << "where" << oUser.userid() << "then " << oUser.gender();
//        birthdaySql << "where" << oUser.userid() << "then " << oUser.birthday();
//        if ( uCouter >= MAX_UPATE_SQL_RECORD ) {
//            // 生成实际的sql语句
//            std::string idSqlStr = idSql.str();
//            //移除最后一个','
//            idSqlStr.pop_back();
//            std::stringstream sql;
//            sql << "update User set name = case ID " << nameSql.str()
//                << " end, password = case ID " << passwordSql.str()
//                << " end, gender = case ID " << genderSql.str()
//                << " end, birthday = case ID " << birthdaySql.str()
//                << " end where ID in ( " << idSql.str() << ')';
//            idSql.str(""), nameSql.str(""), passwordSql.str(""), genderSql.str(""), birthdaySql.str("");
//            sqlList.push_back( std::move( idSqlStr ) );
//            uCouter = 0;
//        }
//        ++uCouter;
//    }
//    if ( uCouter ) {
//        // 生成实际的sql语句
//        std::string idSqlStr = idSql.str();
//        //移除最后一个, 
//        idSqlStr.pop_back();
//        std::stringstream sql;
//        sql << "update User set name = case ID " << nameSql.str()
//            << " end, password = case ID " << passwordSql.str()
//            << " end, gender = case ID " << genderSql.str()
//            << " end, birthday = case ID " << birthdaySql.str()
//            << " end where ID in ( " << idSql.str() << ')';
//        sqlList.push_back( std::move( idSqlStr ) );
//    }
//    return sqlList;
//}

int DBConvert::insert_user( const baseproto::UserInfo& oPBUser ) {
    // <是否修改, 用户对象>
    DBUser oNewDBUser;
    oNewDBUser.from_protobuf( oPBUser );
    oNewDBUser.set_update_flag( true );
    std::pair<UserMap::iterator, bool> oInsertRes;
    LOG_INFO( "Will insert user : %s", oPBUser.ShortDebugString().c_str() );
    {
        // 锁定资源(独占)
        std::unique_lock<std::shared_mutex> oLock( m_oMutexList[ENM_TABLE_USER] );
        oInsertRes = m_oUserMap.insert( std::make_pair( oPBUser.userid(), std::move( oNewDBUser ) ) );
    }
    if ( !oInsertRes.second ) {
        LOG_ERR( "A hash table insert conflict occurred, user info", oPBUser.ShortDebugString().c_str() );
        return -1;
    }
    return 0;
}

void DBConvert::save_user_to_database() {
    LOG_INFO( "Start save user table to database" );
    mysqlpp::Query oUpdate( &m_connector );
    //TODO 待优化, 暂时的解决方案是拷贝需要更新的字段到数组当中
    std::vector<DBUser> oUserVec;
    {
        //锁定用户表
        std::shared_lock<std::shared_mutex> oLock( m_oMutexList[ENM_TABLE_USER] );
        for( auto &[_, oDBUser] : m_oUserMap ) {
            if ( oDBUser.get_update_flag() ) {
                // 合并用户的离线数据
                baseproto::MsgBinData oTmpMsgData;
                std::string buffer;
                // 先反序列化原始离线数据
                oDBUser.msgBinData.to_string( buffer );
                oTmpMsgData.ParseFromString( buffer );
                // 合并离线数据
                oTmpMsgData.MergeFrom( oDBUser.get_msg_data() );
                // 序列化离线消息数据
                oDBUser.msgBinData = std::move( oTmpMsgData.SerializeAsString() );
                oDBUser.clear_msg_data(); //清空临时离线消息

                oUserVec.push_back( oDBUser );
                oDBUser.set_update_flag( false ); //重置更新标志
            }
        }
    }
    if ( oUserVec.empty() ) {
        LOG_WAR( "No data has been modified and the user does not need to be saved" );
        return;
    }
    LOG_INFO( "Check fini, will save user num : %u", oUserVec.size() );
    //TODO 开始操作数据库
    mysqlpp::Transaction oTrans( m_connector ); //事务管理
    try {
        oUpdate.replace( oUserVec.begin(), oUserVec.end() ); //更新数据到数据库
        LOG_DBG( "Exec sql : %s", oUpdate.str().c_str() );
        auto oUpdateRes = oUpdate.execute();
        LOG_INFO( "Updating User Data : %s", oUpdateRes.info() );
    } catch ( std::exception& e ) {
        LOG_ERR( "An exception occurred while saving data!, error info : %s", e.what() );
        oTrans.rollback();
        return;
    }
    oTrans.commit();
}

// 保存系统信息
void DBConvert::save_system_to_database() {
    LOG_INFO( "Start save system info" );
    mysqlpp::Transaction oTrans( m_connector ); //事务管理
    try {
        mysqlpp::Query oUpdate( &m_connector );
        // 锁定系统表
        std::shared_lock<std::shared_mutex> oLock( m_oMutexList[ENM_TABLE_SYS] );
        auto& oSystemObj = SystemMgr::instance().get_system_object();
        LOG_INFO( "New system obj : userid : %lu, group id : %lu", 
                oSystemObj.cur_user_id, oSystemObj.cur_group_id );
        oUpdate.replace( SystemMgr::instance().get_system_object() );
        LOG_DBG( "Exec sql : %s", oUpdate.str().c_str() );
        auto oUpdateRes = oUpdate.execute();
        LOG_INFO( "Update system data : %s", oUpdateRes.info() );
    } catch ( std::exception& e ) {
        LOG_ERR( "An exception occurred while saving data!, error info : %s", e.what() );
        oTrans.rollback();
        return;
    }
    oTrans.commit();
}

void DBConvert::get_user_by_id( uint64_t ullUserID, baseproto::UserInfo& oPBUser ) noexcept {
    // 锁定用户表
    std::shared_lock<std::shared_mutex> oLock( m_oMutexList[ENM_TABLE_USER] );
    if ( auto pRes = m_oUserMap.find( ullUserID ); pRes != m_oUserMap.end() ) {
        auto& oUser = pRes->second;
        oUser.to_protobuf( oPBUser );
        // 清空离线消息数据
        oUser.msgBinData = mysqlpp::sql_blob();
        oUser.clear_msg_data();
    }
    return;
}

// 添加消息到数据库
void DBConvert::add_msg_to_user( baseproto::UserMessage& oMessage ) {
    // 锁定用户表
    std::shared_lock<std::shared_mutex> oLock( m_oMutexList[ENM_TABLE_USER] );
    auto pRes = m_oUserMap.find( oMessage.source() );
    if ( m_oUserMap.end() == pRes ) {
        LOG_ERR( "Description Failed to add an offline message, user not found, package : %s", 
            oMessage.ShortDebugString().c_str() );
        return;
    }
    auto& oUser = pRes->second;
    oUser.add_msg( oMessage );
}

}
