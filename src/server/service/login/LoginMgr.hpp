/*
    > File Name: LoginMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月11日 星期一 14时19分14秒
*/

#ifndef __LOGINMGR_EDC__
#define __LOGINMGR_EDC__

#include "base/Singleton.hpp"
#include <cstdint>
#include <unordered_map>
#include "ss_database.pb.h"
#include "ss_login.pb.h"
#include "cs_login.pb.h"

namespace Service {

class User;
    
class LoginMgr : public Edc::Singleton<LoginMgr>{
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    // 登录验证信息: <用户ID, 登录IP | 验证Key>
    std::unordered_map<uint64_t, uint64_t> m_oVerifyInfo;
    
//Static Member Variables
protected:
    
//Member Function
public:
    LoginMgr() = default;
    ~LoginMgr() = default;
    LoginMgr& operator=( const LoginMgr& ) = default;

    void init();

    //处理登录请求
    void hanle_login_req( uint64_t ullSocketID, uint64_t uSeqID, const ss::SSLoginReq& oReq );
    //登录请求实体
    int proc_login_req( uint64_t ullSocketID, uint32_t uSeqID, const ss::SSLoginReq& oReq, ss::SSLoginRes& oRes );
    // 处理查询用户结果( 用户初始化请求回包 )
    void handle_query_user( uint64_t ullSocketID, uint64_t uSeqID, ss::SSQuerySingleUserRes& oReq );
    // 处理客户端退出登录请求
    void handle_client_logout_req( User& oUser, uint64_t uSeqID, const cs::CSLogoutReq& oReq );
    // 处理服务器退出登录请求
    void handle_server_logout_req( uint64_t uSeqID, const ss::SSLogoutReq& oReq );
    // 实体退出登录函数( 注:执行该函数后oUser对象将失效 )
    int proc_user_logout( User& oUser );
    // 处理用户初始化请求
    void handle_user_init_req( uint64_t ullSocketID, uint64_t uSeqID, const cs::CSUserInitReq& oReq );
    // 用户初始化实体
    int proc_user_init( uint64_t ullSocketID, uint64_t uSeqID, const cs::CSUserInitReq& oReq, cs::CSUserInitRes& oRes );
    // 处理同步用户状态到Global的结果
    void hanlde_sync_user_to_global_res( const ss::SSLogoutRes& oRes );
    // 处理同步用户状态的结果
//Static Member Function
public:
    
};

}

#endif
