#include "WinSearch.h"
#include "ui_WinSearch.h"
#include "Mgr/WindowsMgr.h"
#include "cs_friend.pb.h"
#include "cs_enum.pb.h"
#include "Mgr/MessageMgr.h"
#include "ui_UserItem.h"
#include <QMessageBox>
#include "WinUser/WinUserInfo.h"

WinSearch::WinSearch(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WinSearch)
{
    ui->setupUi(this);
}

WinSearch::~WinSearch()
{
    delete ui;
}

void WinSearch::add_item_to_userlist(UserItem *pItem)
{
    QListWidgetItem* pBaseItem = new QListWidgetItem;
    pBaseItem->setSizeHint( pItem->sizeHint() );
    ui->listUser->addItem(pBaseItem);
    ui->listUser->setItemWidget(pBaseItem, pItem);
}

void WinSearch::clear_userlist()
{
    ui->listUser->clear();
}

void WinSearch::on_BtnSearch_clicked()
{
    std::string sUsername = ui->InUsername->text().toStdString();
    if ( sUsername.empty() ) {
        QMessageBox::information(this, QMessageBox::tr("用户名为空!"),QMessageBox::tr("搜索的用户名不能为空!"), QMessageBox::Ok, QMessageBox::Ok);
        return;
    }
    // 发送查询请求
    cs::CSQueryUserNameReq oReq;
    oReq.set_username(std::move(sUsername));
    Edc::Singleton<MessageMgr>::Instance().send_request_to_service( cs::CS_QUERY_USER_NAME_REQ, oReq );
}


void WinSearch::on_BtnReturn_clicked()
{
    this->hide();
    WindowsMgr::Instance().close_window(WindowsMgr::ENM_WIN_SEARCH);
    WindowsMgr::Instance().show_window(WindowsMgr::ENM_WIN_CHAT);
}


void WinSearch::on_listUser_itemSelectionChanged()
{

}


void WinSearch::on_listUser_itemDoubleClicked(QListWidgetItem *item)
{
    UserItem* pUserItem = dynamic_cast<UserItem*>( ui->listUser->itemWidget( item ) );
    if ( !pUserItem ) {
        qDebug("There is no corresponding widget for this column");
        return;
    }
    auto pWinUserInfo = new WinUserInfo;
    pWinUserInfo->set_userinfo( *pUserItem );
    pWinUserInfo->show();
}

