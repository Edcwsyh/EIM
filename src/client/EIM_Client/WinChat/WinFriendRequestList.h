#ifndef WINFRIENDREQUESTLIST_H
#define WINFRIENDREQUESTLIST_H

#include <QWidget>
#include <QListWidget>

namespace Ui {
class WinFriendRequestList;
}

class WinFriendRequestList : public QWidget
{
    Q_OBJECT

public:
    explicit WinFriendRequestList(QWidget *parent = nullptr);
    ~WinFriendRequestList() override;

    void update_request_list();

    virtual void closeEvent(QCloseEvent *e) override;

private slots:
    void on_listRequest_itemDoubleClicked(QListWidgetItem *item);

private:
    Ui::WinFriendRequestList *ui;
};

#endif // WINFRIENDREQUESTLIST_H
