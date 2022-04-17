/*
    > File Name: GlobalDBMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月19日 星期六 13时15分08秒
*/

#ifndef __GLOBALDBMGR_EDC__
#define __GLOBALDBMGR_EDC__

#include "BaseDBMgr.hpp"
#include "base/Singleton.hpp"
#include "base_user.pb.h"

namespace ss {

typedef SSUpdateUserReq SSUpdateUserNotify;

}

namespace EIM {

class GlobalDBMgr : public Edc::BaseDBMgr, public Edc::Singleton<GlobalDBMgr> {
//Type
public:
    typedef ::google::protobuf::RepeatedPtrField< ::baseproto::UserInfo> PBUserList;
    
//Constant
public:
protected:
    
//Member Variables
protected:
    // Database进程的服务端口
    //uint32_t m_uPort;
    
//Static Member Variables
protected:
    
//Member Function
public:
    GlobalDBMgr() = default;
    explicit GlobalDBMgr( const GlobalDBMgr& ) = delete;
    explicit GlobalDBMgr( GlobalDBMgr&& ) = delete;
    ~GlobalDBMgr() = default;
    GlobalDBMgr& operator=( const GlobalDBMgr& ) = default;
    GlobalDBMgr& operator=( GlobalDBMgr&& ) = delete;

    void init();

    // 创建用户请求
    void create_user( uint64_t ullClientSocketID, uint64_t uSeqID, const baseproto::UserInfo& oPBUser ) noexcept;
    // 处理创建用户结果
    void handle_create_user_res( uint64_t ullSeqID,  const ss::SSAddUserRes& oSSRes ) ;
    //查询用户数据请求
    void query_all_user() noexcept;
    // 处理查询所有用户结果
    void handle_query_user_res( const ss::SSQueryAllUserRes& oSSRes ) ;
    // 处理更新用户的通知
    void handle_updaye_user_notify( const ss::SSUpdateUserNotify& oSSNotify );
    // 初始化数据库相关数据
    virtual void init_data_from_database() override;
    // 设置Database 的服务端口
    //void set_port( uint32_t uPort ) noexcept { m_uPort = uPort; }
    // 获取Database 的服务端口
    //uint32_t get_port () const noexcept { return m_uPort; }
    // 测试database进程的服务端口
    void test_database_server_connect() const;
    // 保存用户数据
    void save_user_to_database( baseproto::UserInfo& oPBUser );
//Static Member Function
public:
    
};

}
#endif
