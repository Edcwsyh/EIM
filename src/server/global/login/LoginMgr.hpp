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
    enum ErrorCode {
        ERR_EXIST_USER = 100000,  //用户已存在
        ERR_NO_USER,  //用户不存在
        ERR_PASSWORD_ERROR, //密码错误
        ERR_USER_NOT_LOGIN, //用户未登录
    };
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
    void handle_register_req( uint32_t uSeqID, uint64_t ullSocketID, const cs::CSRegisterReq& stReq );
    //处理登录请求
    void handle_login_req( uint32_t uSeqID, uint64_t ullSocketID, const cs::CSLoginReq& stReq );
    //处理登出请求
    void handle_logout_req( uint32_t uSeqID, uint64_t ullSocketID, const cs::CSLogoutReq& stReq);

    //处理注册请求实体
    int proc_register( const cs::CSRegisterReq& oCSReq, cs::CSRegisterRes& oCSRes );
    //处理登录请求实体
    int proc_login( const cs::CSLoginReq& oCSReq, cs::CSLoginRes& oCSRes, uint64_t ullSocketID );
    //处理登出请求实体
    int proc_logout( GlobalUser& oUser, const cs::CSLogoutReq& oCSReq, cs::CSLogoutRes& oCSRes );

    //TODO 下线相关函数
    int user_logout( GlobalUser& oUser );

    
//Static Member Function
public:
    
};

}
#endif
