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
#include "ss_database.pb.h"
#include "ss_login.pb.h"
#include "cs_friend.pb.h"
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
    LoginMgr& operator=( const LoginMgr& ) = default;

    void init();

    //客户端请求
    //处理注册请求
    void handle_register_req( uint64_t uSeqID, uint64_t ullSocketID, const cs::CSRegisterReq& stReq );
    //处理登录请求
    void handle_login_req( uint64_t uSeqID, uint64_t ullSocketID, const cs::CSLoginReq& stReq );
    //处理登出请求( Service的请求 )
    void handle_logout_req( uint64_t uSeqID, uint64_t ullSocketID, const ss::SSLogoutReq& oReq);
    //处理登出结果( 请求至Service )
    void handle_logout_res( uint64_t uSeqID, uint64_t ullSocketID, const ss::SSLogoutRes& oRes);

    // Service进程回包
    // 处理登录回包
    void handle_login_res( uint64_t uSeqID, ss::SSLoginRes& stReq ) const noexcept;

    //database 进程回包
    void proc_register_res( uint64_t ullClientSocketID, uint64_t uSeqID, const ss::SSAddUserRes& oRes);

    //处理查询好友列表请求
    void hanle_query_friend_req( uint64_t ullSocketID, uint64_t uSeqID, const cs::CSQueryFriendListReq& oReq );
    int proc_query_friend_req(GlobalUser& oUser,  const cs::CSQueryFriendListReq& oReq, cs::CSQueryFriendListRes& oRes );

private:
    // 处理登出结果实体
    int proc_ss_logout_res( GlobalUser& oUser, const ss::SSLogoutRes& oReq );
    // 处理登录回包实体
    int proc_login_res( const GlobalUser& oUser, const ss::SSLoginRes& stReq, cs::CSLoginRes& stRes ) const;

    //处理注册请求实体
    int proc_register( const cs::CSRegisterReq& oCSReq, uint64_t ullSocketID, uint64_t uSeqID );
    //处理登录请求实体
    int proc_login( const cs::CSLoginReq& oCSReq, cs::CSLoginRes& oCSRes, uint64_t ullSocketID, uint64_t uSeqID );
    //处理登出请求实体
    int proc_logout( GlobalUser& oUser, const ss::SSLogoutReq& oCSReq, ss::SSLogoutRes& oCSRes, uint64_t uSeqID );

    //TODO 登录相关函数
    // 登录Service进程
    int user_login_to_service( GlobalUser& oUser, uint64_t uSeqID, uint32_t uLoginIp ) const noexcept;

    //TODO 登出相关函数
    /**
     * @description user_logout 
     *
     * @param uSeqID 客户端发送的序列ID
     * @param oUser 用户对象
     * @param ullSocketID 发送重复登录时请求登录方的SocketID，0表示正常登录
     *
     * @return 
     */
    int user_logout( uint64_t uSeqID, GlobalUser& oUser, uint64_t ullSocketID = 0 );


    
//Static Member Function
public:
    
};

}
#endif
