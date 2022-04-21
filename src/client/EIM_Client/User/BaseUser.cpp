#include "BaseUser.h"

void BaseUser::from_protobuf(const baseproto::UserInfo& oPBUserInfo)
{
    m_ullUserID = oPBUserInfo.userid();
    m_account = oPBUserInfo.account();
    m_name = oPBUserInfo.username();
}
