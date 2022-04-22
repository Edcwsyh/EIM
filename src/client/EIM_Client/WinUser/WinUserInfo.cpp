#include "WinUserInfo.h"
#include "ui_WinUserInfo.h"
#include "UI/UserItem.h"

WinUserInfo::WinUserInfo(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WinUserInfo)
{
    ui->setupUi(this);
}

WinUserInfo::~WinUserInfo()
{
    qDebug("destructor WinUserInfo");
    delete ui;
}

void WinUserInfo::closeEvent(QCloseEvent *e)
{
    // 关闭窗口时释放此窗口
    delete this;
}

void WinUserInfo::set_userinfo(const UserItem & oUserInfo)
{
    ui->TxtUsernameDisplay->setText( oUserInfo.get_username() );
    ui->TxtAccountDisplay->setText( oUserInfo.get_account() );
}
