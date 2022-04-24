#ifndef LOGINMESSAGEHANDLER_H
#define LOGINMESSAGEHANDLER_H

#include "cs_login.pb.h"
#include "cs_friend.pb.h"
#include "Base/Singleton.hpp"

class LoginMessageHandler : public Edc::Singleton<LoginMessageHandler>
{
public:
    LoginMessageHandler();

    // 处理Global登录
    void handle_global_login(const cs::CSLoginRes& oRes);
    // 处理注册
    void handle_register_result(const cs::CSRegisterRes& oRes);
    // 处理用户初始化
    void handle_user_init_result(const cs::CSUserInitRes& oRes);
    // 处理退出登录结果
    void handle_logout_result(const cs::CSLogoutRes& oRes);
    // 处理查询好友列表协议
    void handle_query_friend_list_result(const cs::CSQueryFriendListRes& oRes);
    // 处理重复登录
    void handle_repeat_login(const cs::CSRepeatLoginNotify& oRes);
};

#endif // LOGINMESSAGEHANDLER_H
