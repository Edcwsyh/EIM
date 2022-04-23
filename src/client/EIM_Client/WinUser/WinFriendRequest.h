#ifndef WINFRIENDREQUEST_H
#define WINFRIENDREQUEST_H

#include <QWidget>

namespace Ui {
class WinFriendRequest;
}

class UserItem;

class WinFriendRequest : public QWidget
{
    Q_OBJECT

public:
    explicit WinFriendRequest(QWidget *parent = nullptr);
    explicit WinFriendRequest(uint64_t ullUserID, const QString& username, QWidget *parent = nullptr);

    virtual void closeEvent(QCloseEvent *e) override;
    ~WinFriendRequest() override;

private slots:

    void on_BtnSendRequest_clicked();

private:
    Ui::WinFriendRequest *ui;
    uint64_t m_ullUserID;
};

#endif // WINFRIENDREQUEST_H
