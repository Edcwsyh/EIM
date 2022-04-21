#ifndef LOGINMESSAGEHANDLER_H
#define LOGINMESSAGEHANDLER_H

#include "cs_login.pb.h"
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
};

#endif // LOGINMESSAGEHANDLER_H
