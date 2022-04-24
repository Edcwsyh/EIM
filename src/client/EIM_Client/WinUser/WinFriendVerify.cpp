#include "WinFriendVerify.h"
#include "ui_WinFriendVerify.h"
#include "cs_enum.pb.h"
#include "cs_friend.pb.h"
#include "Mgr/MessageMgr.h"
#include "User/LocalUser.h"
#include "User/FriendRequestListMgr.h"
#include "Mgr/WindowsMgr.h"

WinFriendVerify::WinFriendVerify(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WinFriendVerify)
{
    ui->setupUi(this);
}

void WinFriendVerify::set_userinfo(const UserItem &oUserInfo)
{
    m_ullUserID = oUserInfo.get_userid();
    m_uIdx = oUserInfo.get_idx();
    ui->TxtUsernameDisplay->setText( oUserInfo.get_username() );
    ui->TxtAccountDisplay->setText( oUserInfo.get_account() );
    ui->TxtVerifyInfoDisplay->setText( oUserInfo.get_verify_info().c_str() );
    ui->TxtVerifyInfoDisplay->setReadOnly(true);
}

WinFriendVerify::~WinFriendVerify()
{
    delete ui;
}

void WinFriendVerify::closeEvent(QCloseEvent *e)
{
    delete this;
}

void WinFriendVerify::on_BtnRefuse_clicked()
{
    cs::CSResponAddReq oReq;
    oReq.set_result( false );
    oReq.set_userid( m_ullUserID );
    oReq.set_msgidx( m_uIdx );
    Edc::Singleton<MessageMgr>::Instance().send_request_to_service( cs::CS_RESPOND_ADD_REQ, oReq );
    ui->BtnAgree->setEnabled(false);
    ui->BtnRefuse->setEnabled(false);
    // 删除申请队列
    FriendRequestListMgr::Instance().remove_request( m_ullUserID );
}


void WinFriendVerify::on_BtnAgree_clicked()
{
    cs::CSResponAddReq oReq;
    oReq.set_result( true );
    oReq.set_userid( m_ullUserID );
    oReq.set_msgidx( m_uIdx );
    // 同意的情况下将用户添加到好友列表
    Edc::Singleton<MessageMgr>::Instance().send_request_to_service( cs::CS_RESPOND_ADD_REQ, oReq );
    ui->BtnAgree->setEnabled(false);
    ui->BtnRefuse->setEnabled(false);
    BaseUser oUser;
    oUser.set_user_id( m_ullUserID );
    oUser.set_account( ui->TxtAccountDisplay->text().toStdString() );
    oUser.set_name( ui->TxtUsernameDisplay->text().toStdString() );
    LocalUser::Instance().add_firend( std::move( oUser ) );
    // 同时删除申请队列
    FriendRequestListMgr::Instance().remove_request( m_ullUserID );
}

