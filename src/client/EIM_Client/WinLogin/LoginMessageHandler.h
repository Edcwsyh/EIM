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
    // 处理重复登录
    void handle_repeat_login(const cs::CSRepeatLoginNotify& oRes);

    void proc_tmp_msg( const baseproto::MsgBinData& oMsgData); //处理临时消息
private:
    void proc_private_chat_msg( const baseproto::UserMessage& oMsg ); //处理私聊消息

};

#endif // LOGINMESSAGEHANDLER_H
