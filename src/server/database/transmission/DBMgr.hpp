/*
    > File Name: DBMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月24日 星期四 10时24分30秒
*/

#ifndef __DBMGR_EDC__
#define __DBMGR_EDC__

#include "base/Singleton.hpp"
#include "base_message.pb.h"
#include "base_user_message.pb.h"
#include "ss_database.pb.h"
#include <functional>

namespace DB {

class DBMgr : public Edc::Singleton<DBMgr> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    
//Static Member Variables
protected:
    
//Member Function
public:
    DBMgr() = default;
    explicit DBMgr( const DBMgr& ) = delete;
    explicit DBMgr( DBMgr&& ) = delete;
    ~DBMgr() = default;
    DBMgr& operator=( const DBMgr& ) = default;
    DBMgr& operator=( DBMgr&& ) = delete;

    void init();

    //查询请求
    void handle_query_all_user_req( uint64_t ullSocketID, uint32_t uSeqID, const ss::SSQueryAllUserReq& oSSReq );
    int proc_query_user( const ss::SSQueryAllUserReq& oSSReq, ss::SSQueryAllUserRes& oSSRes );

    //保存用户请求
    void handle_save_user_req( uint64_t ullSocketID, uint32_t uSeqID, const ss::SSUpdateUserReq& oSSReq );
    int proc_save_user( const ss::SSUpdateUserReq& oSSReq, ss::SSUpdateUserRes& oSSRes );

    //添加用户请求
    void handle_add_user_req( uint64_t ullSocketID, uint32_t uSeqID, ss::SSAddUserReq& oSSReq );
    int proc_add_user( ss::SSAddUserReq& oSSReq, ss::SSAddUserRes& oSSRes );
    // 查询单个用户请求
    void handle_query_single_user( uint64_t ullSocketID, uint64_t uSeqID, const ss::SSQuerySingleUserReq& oReq );
    int proc_query_single_user( const ss::SSQuerySingleUserReq& oReq, ss::SSQuerySingleUserRes& oRes );
    //消息转发请求
    void handle_forward_req( baseproto::UserMessage& oMsg );
//Static Member Function
public:
    
};

}
#endif
