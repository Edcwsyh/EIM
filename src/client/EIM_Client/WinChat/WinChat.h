#ifndef WINCHAT_H
#define WINCHAT_H

#include <QWidget>
#include <QListWidget>

namespace Ui {
class WinChat;
}

namespace baseproto{
class UserMessage;
}

class BaseUser;

class WinChat : public QWidget
{
    Q_OBJECT

public:
    explicit WinChat(QWidget *parent = nullptr);
    virtual ~WinChat() override;

    void init_windows();

    void add_friends( const BaseUser& oUser );
    void update_friends();
    void update_username();

    void add_chat_history( const baseproto::UserMessage& oMsg );
    void refersh_chat_history(); //刷新聊天记录
private:
    void add_private_chat_history( const baseproto::UserMessage& oMsg );
private slots:

    void on_BtnLogout_clicked();

    void on_BtnAddFriend_clicked();

    void on_BtnUserInfo_clicked();

    void on_BtnFriendRequest_clicked();

    void on_listFriend_itemClicked(QListWidgetItem *item);

    void on_listFriend_itemDoubleClicked(QListWidgetItem *item);

    void on_BtnUpdatePwd_clicked();

    void on_BtnSend_clicked();

private:
    uint64_t m_ullChatUserID;
    Ui::WinChat *ui;
};

#endif // WINCHAT_H
