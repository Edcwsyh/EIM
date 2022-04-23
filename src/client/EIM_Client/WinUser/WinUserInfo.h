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

    uint64_t get_userid() const noexcept {return m_ullUserID;}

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
