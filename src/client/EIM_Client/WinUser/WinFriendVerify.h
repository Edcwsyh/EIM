#ifndef WINFRIENDVERIFY_H
#define WINFRIENDVERIFY_H

#include "UI/UserItem.h"
#include <QWidget>

namespace Ui {
class WinFriendVerify;
}

class WinFriendVerify : public QWidget
{
    Q_OBJECT

public:
    explicit WinFriendVerify(QWidget *parent = nullptr);
    void set_userinfo( const UserItem& );
    ~WinFriendVerify() override;

    uint64_t get_userid() const noexcept {return m_ullUserID;}

    virtual void closeEvent(QCloseEvent *e) override;

private slots:
    void on_BtnRefuse_clicked();

    void on_BtnAgree_clicked();

private:
    Ui::WinFriendVerify *ui;
    uint64_t m_ullUserID;
};

#endif // WINFRIENDVERIFY_H
