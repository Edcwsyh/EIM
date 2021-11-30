/*
    > File Name: User.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月26日 星期五 17时20分21秒
*/

#include "User.hpp"
#include "cs_user.pb.h"
#include <algorithm>

namespace EIMStruct{

User::User( uint32_t ID, uint32_t account, std::string& name, std::string& password, 
        uint32_t gender, uint64_t birthday  ) 
    : m_ID( ID ), m_account( account ), m_name( name ), m_password( password ), m_gender( gender ), 
      m_birthday( birthday ), m_friendList(nullptr), m_socket( nullptr ), m_taskCounter( USER_STATE_OFFLINE ) 
    {  }

User::~User()
{
    logout();
}

void User::login() {
    if ( online() ) {
        //TODO 通知在线设备在异地登录并断开连接
        delete m_socket;
    }
}

void User::logout() {
    if ( m_socket ) {
        delete m_socket;
        m_socket = nullptr;
    }
    if ( m_friendList ) {
        delete m_friendList;
        m_friendList = nullptr;
    }
    if ( m_groupList ) {
        delete m_groupList;
        m_groupList = nullptr;
    }
}

cs::CSUserInfo User::to_protobuf() const {
    cs::CSUserInfo userInfo;
    to_protobuf( userInfo );
    return std::move( userInfo );
}

void User::to_protobuf( cs::CSUserInfo& userInfo ) const {
    userInfo.set_account( m_account );
    userInfo.set_username( m_name );
    userInfo.set_gender( m_gender );
    userInfo.set_birthday( m_birthday );
    userInfo.set_state( online() ? cs::CSUserInfo::USER_STATE_ONLINE : cs::CSUserInfo::USER_STATE_OFFINE );
}

}
