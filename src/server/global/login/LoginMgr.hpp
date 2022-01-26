/*
    > File Name: LoginMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月26日 星期三 14时33分00秒
*/

#ifndef __LOGINMGR_EDC__
#define __LOGINMGR_EDC__

#include "BaseMgr.hpp"
#include "base/Singleton.hpp"
#include "cs_login.pb.h"

namespace EIM {

class LoginMgr : public Edc::Singleton<LoginMgr> {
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
    LoginMgr() = default;
    ~LoginMgr() = default;
    LoginMgr& operator=( LoginMgr& ) = default;

    void init();

    //处理注册请求
    void handle_register_req( const cs::CSRegisterReq& stReq, cs::CSRegisterRes& stRes );
    //处理登录请求
    void handle_login_req( const cs::CSLoginReq& stReq, cs::CSLoginRes& stRes );
    //处理登出请求
    void handle_logout_req( const cs::CSLogoutReq& stReq, cs::CSLogoutRes& stRes );
//Static Member Function
public:
    
};

}
#endif
