/*
    > File Name: GlobalUser.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月12日 星期六 11时52分01秒
*/

#include "GlobalUser.hpp"
#include <cstdio>

namespace EIM {

std::string GlobalUser::debug_info() const noexcept {
    char buffer[MAX_BUFFER_SIZE];
    snprintf( buffer, MAX_BUFFER_SIZE, "user id : %lu, account : %s, socket id : %lu, server id : %lu", 
            m_ullUserID, m_account.c_str(), m_ullSocketID, m_ullSocketID );
    return buffer;
}

void GlobalUser::to_base_protocol(baseproto::UserInfo& oCSUser) const noexcept {
    oCSUser.set_userid( m_ullUserID );
    oCSUser.set_account( m_account );
    oCSUser.set_username( m_username );
    oCSUser.set_gender( m_gender );
    oCSUser.set_birthday( m_birthday );
}

void GlobalUser::to_protocol_user( baseproto::UserInfo& oCSUser ) const noexcept {
    to_base_protocol( oCSUser );
    oCSUser.set_passowrd( m_password );
}

void GlobalUser::from_protocol_user( const baseproto::UserInfo& oCSUser ) noexcept {
    m_ullUserID = oCSUser.userid();
    m_account = oCSUser.account();
    m_password = oCSUser.passowrd();
    m_username = oCSUser.username();
    m_gender = oCSUser.gender();
    m_birthday = oCSUser.birthday();
}

void GlobalUser::from_protocol_modify( const baseproto::UserInfo& oCSUser ) noexcept {
    m_password = oCSUser.passowrd();
    m_username = oCSUser.username();
    m_gender = oCSUser.birthday();
    m_birthday = oCSUser.birthday();
}

}
