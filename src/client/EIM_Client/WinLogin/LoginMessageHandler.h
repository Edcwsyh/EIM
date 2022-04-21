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
};

#endif // LOGINMESSAGEHANDLER_H
