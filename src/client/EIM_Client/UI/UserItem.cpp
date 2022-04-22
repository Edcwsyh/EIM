#include "UserItem.h"
#include "ui_UserItem.h"

UserItem::UserItem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::UserItem)
{
    ui->setupUi(this);
}

UserItem::~UserItem()
{
    delete ui;
}

QString UserItem::get_account() const noexcept
{
    return ui->TxtAccount->text();
}

QString UserItem::get_username() const noexcept
{
    return ui->TxtUsername->text();
}

void UserItem::set_account(const QString &account)
{
    ui->TxtAccount->setText(account);
}

void UserItem::set_username(const QString &username)
{
    ui->TxtUsername->setText(username);
}
