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
#include "ss_database.pb.h"
#include "ss_login.pb.h"

namespace Service {
    
class LoginMgr : public Edc::Singleton<LoginMgr>{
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
    LoginMgr& operator=( const LoginMgr& ) = default;

    void init();

    //处理登录请求
    void hanle_login_req( uint64_t ullSocketID, uint64_t uSeqID, const ss::SSLoginReq& oReq );
    //登录请求实体
    int proc_login_req( const ss::SSLoginReq& oReq, ss::SSLoginRes& oRes );
    // 处理查询用户结果
    void handle_query_user( uint64_t ullSocketID, uint64_t uSeqID, ss::SSQuerySingleUserRes& oReq );
    // 
//Static Member Function
public:
    
};

}

#endif
