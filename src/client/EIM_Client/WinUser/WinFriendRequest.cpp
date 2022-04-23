#include "WinFriendRequest.h"
#include "ui_WinFriendRequest.h"
#include "UI/UserItem.h"
#include "cs_friend.pb.h"
#include "cs_enum.pb.h"
#include "Mgr/MessageMgr.h"
#include <QMessageBox>

WinFriendRequest::WinFriendRequest(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WinFriendRequest)
{
    ui->setupUi(this);
}

WinFriendRequest::WinFriendRequest(uint64_t ullUserID, const QString &username, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WinFriendRequest),
    m_ullUserID(ullUserID)
{
    ui->setupUi(this);
    ui->InUsername->setText( username );
    ui->InUsername->setEnabled(false);
}

void WinFriendRequest::closeEvent(QCloseEvent *e)
{
    delete this;
}

WinFriendRequest::~WinFriendRequest()
{
    delete ui;
}

void WinFriendRequest::on_BtnSendRequest_clicked()
{
    cs::CSAddFriendReq oReq;
    oReq.set_userid( m_ullUserID );
    oReq.set_verifyinfo( ui->InVerifyInfo->toPlainText().toStdString() );
    Edc::Singleton<MessageMgr>::Instance().send_request_to_service( cs::CS_ADD_FRIREND_REQ, oReq );
    ui->BtnSendRequest->setEnabled(false);
}

