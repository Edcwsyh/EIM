#ifndef WINUSERINFO_H
#define WINUSERINFO_H

#include <QWidget>

namespace Ui {
class WinUserInfo;
}

class UserItem;
class BaseUser;
class LocalUser;

class WinUserInfo : public QWidget
{
    Q_OBJECT

public:
    explicit WinUserInfo(QWidget *parent = nullptr);
    ~WinUserInfo() override;

    virtual void closeEvent(QCloseEvent *e) override;

    void set_userinfo( const UserItem& );
    void set_userinfo( const BaseUser& );
    void set_userinfo( const LocalUser& );
    void set_friendInfo(const UserItem&);

    uint64_t get_userid() const noexcept {return m_ullUserID;}

    void set_btn_name( const char* name );
private:
    void send_del_friend_request();

private slots:
    void BtnAddFriend_clicked();
    void BtnDelFriend_clicked();
    void BtnModifyUserInfo_clicked();
    void BtnConfirmModify_clicked();

private:
    Ui::WinUserInfo *ui;

    uint64_t m_ullUserID;
};

#endif // WINUSERINFO_H
