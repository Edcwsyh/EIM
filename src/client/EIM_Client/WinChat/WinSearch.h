#ifndef WINSEARCH_H
#define WINSEARCH_H

#include <QWidget>
#include <QListWidgetItem>
#include "UI/UserItem.h"

namespace Ui {
class WinSearch;
}

class WinSearch : public QWidget
{
    Q_OBJECT

public:
    explicit WinSearch(QWidget *parent = nullptr);
    virtual ~WinSearch() override;
    void add_item_to_userlist( UserItem* pItem ); //向用户列表中添加信息
    void clear_userlist(); //清空用户列表

private slots:
    void on_BtnSearch_clicked();

    void on_BtnReturn_clicked();

    void on_listUser_itemSelectionChanged();

    void on_listUser_itemDoubleClicked(QListWidgetItem *item);

private:
    Ui::WinSearch *ui;
};

#endif // WINSEARCH_H
