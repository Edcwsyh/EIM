/*
    > File Name: LoginMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月26日 星期三 14时33分00秒
*/

#ifndef __LOGINMGR_EDC__
#define __LOGINMGR_EDC__

#include "base/Singleton.hpp"
#include "cs_login.pb.h"
#include "network/Socket.hpp"
#include "user/GlobalUser.hpp"

namespace EIM {

class LoginMgr : public Edc::Singleton<LoginMgr> {
//Type
public:
    
//Constant
public:
    static constexpr int ERR_NOT_USER = 100000; //未找到用户
    static constexpr int ERR_EXIST_USER = 100001; //已存在用户
protected:
    
//Member Variables
protected:
    
//Static Member Variables
protected:
    
//Member Function
public:
    LoginMgr() = default;
    ~LoginMgr() = default;
    LoginMgr& operator=( LoginMgr& ) = default;

    void init();

    //处理注册请求
    void handle_register_req( uint32_t uSeqID, uint64_t ullSocketID, const cs::CSRegisterReq& stReq, cs::CSRegisterRes& stRes );
    //处理登录请求
    void handle_login_req( uint32_t uSeqID, uint64_t ullSocketID, const cs::CSLoginReq& stReq, cs::CSLoginRes& stRes );
    //处理登出请求
    void handle_logout_req( GlobalUser* pUser, uint32_t uSeqID,  const cs::CSLogoutReq& stReq, cs::CSLogoutRes& stRes );

    //处理注册请求实体
    int proc_register( const cs::CSRegisterReq& oCSReq, cs::CSRegisterRes& oCSRes );
    
//Static Member Function
public:
    
};

}
#endif
