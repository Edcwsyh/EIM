#include "BaseUser.h"

void BaseUser::from_protobuf(const baseproto::UserInfo& oPBUserInfo)
{
    m_ullUserID = oPBUserInfo.userid();
    m_account = oPBUserInfo.account();
    m_name = oPBUserInfo.username();
    m_ullBithday = oPBUserInfo.birthday();
    m_uGender = oPBUserInfo.gender();
}

void BaseUser::to_protobuf(baseproto::UserInfo &oPBUser)
{
    oPBUser.set_userid(m_ullUserID);
    oPBUser.set_username(m_name);
    oPBUser.set_account(m_account);
    oPBUser.set_birthday( m_ullBithday );
    oPBUser.set_gender( m_uGender );
}
