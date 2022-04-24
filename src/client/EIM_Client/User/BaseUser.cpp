#include "BaseUser.h"

void BaseUser::from_protobuf(const baseproto::UserInfo& oPBUserInfo)
{
    m_ullUserID = oPBUserInfo.userid();
    m_account = oPBUserInfo.account();
    m_name = oPBUserInfo.username();
}

void BaseUser::to_protobuf(baseproto::UserInfo &oPBUser)
{
    oPBUser.set_userid(m_ullUserID);
    oPBUser.set_username(m_name);
    oPBUser.set_account(m_account);
}
