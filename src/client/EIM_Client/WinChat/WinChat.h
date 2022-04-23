#ifndef WINCHAT_H
#define WINCHAT_H

#include <QWidget>

namespace Ui {
class WinChat;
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

private slots:

    void on_BtnLogout_clicked();

    void on_BtnAddFriend_clicked();

    void on_BtnUserInfo_clicked();

    void on_BtnFriendRequest_clicked();

private:
    Ui::WinChat *ui;
};

#endif // WINCHAT_H
