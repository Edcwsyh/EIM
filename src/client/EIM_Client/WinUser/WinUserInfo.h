#ifndef WINUSERINFO_H
#define WINUSERINFO_H

#include <QWidget>

namespace Ui {
class WinUserInfo;
}

class UserItem;

class WinUserInfo : public QWidget
{
    Q_OBJECT

public:
    explicit WinUserInfo(QWidget *parent = nullptr);
    ~WinUserInfo() override;

    virtual void closeEvent(QCloseEvent *e) override;

    void set_userinfo( const UserItem& );

private:
    Ui::WinUserInfo *ui;
};

#endif // WINUSERINFO_H
