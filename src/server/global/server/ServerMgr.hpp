/*
    > File Name: ServerMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年03月23日 星期三 14时22分56秒
*/

#ifndef __SERVERMGR_EDC__
#define __SERVERMGR_EDC__

#include "BaseServer.hpp"
#include "FrameworkErrorCode.h"
#include "ServerActuator.hpp"
#include "base/Singleton.hpp"
#include "base_user_message.pb.h"
#include "framework/GlobalServer.hpp"
#include "ss_server.pb.h"
#include "ss_database.pb.h"
#include <memory>

namespace EIM {

class ServerMgr : public Edc::Singleton<ServerMgr> {
//Type
public:
private:
    enum ErrorCode {
        //验证密码错误 803000
        ERR_PASSWORD = ::ErrorCode::ENM_BASE_SERVER_MGR_START,
        ERR_SERVER_TYPE, // 803001 服务器类型错误
        ERR_SERVER_ALREADY_EXIST, //803002 服务器已存在
    };
    
//Constant
public:
protected:
    
//Member Variables
protected:
    mutable uint64_t m_ullCurUserID;
    mutable uint64_t m_ullCurGroupID;
    
//Static Member Variables
protected:
    
//Member Function
public:
    ServerMgr() = default;
    explicit ServerMgr( const ServerMgr& ) = delete;
    explicit ServerMgr( ServerMgr&& ) = delete;
    ~ServerMgr() = default;
    ServerMgr& operator=( const ServerMgr& ) = delete;
    ServerMgr& operator=( ServerMgr&& ) = delete;

    void init() noexcept;

    void handle_register_req( uint32_t uSeqID, uint64_t ullSocketID, const ss::SSRegisterServerReq& oReq );
    int proc_register( const ss::SSRegisterServerReq& oReq, ss::SSRegisterServerRes& oRes, uint64_t ullSocketID );

    //查询系统信息
    void init_system_info();
    // 处理查询系统信息结果
    void handle_query_system_info( const ss::SSQuerySystemInfoRes& oRes );

    //注册Database进程
    int register_database_server( std::unique_ptr<GlobalServer>&& pServer, ss::SSRegisterServerRes& oRes );
    //注册Service进程
    int register_service_server( std::unique_ptr<GlobalServer>&& pServer, ss::SSRegisterServerRes& oRes );
    //测试服务器连接
    void test_server_connect( Edc::BaseServer& oServer );
    // 处理转发请求
    void hanlde_forward_req( baseproto::UserMessage& oMsg );
    // 处理群聊消息转发
    void handle_group_forward( baseproto::UserMessage& oMsg );
    // 获取一个全局的userID
    uint64_t get_global_user_id() const noexcept { return m_ullCurUserID++; }
    // 获取一个全局的groupID
    uint64_t get_global_group_id() const noexcept { return m_ullCurGroupID++; }
//Static Member Function
public:
    
};

}

#endif
