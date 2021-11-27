/*
    > File Name: User.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月26日 星期五 17时20分21秒
*/

#include "User.hpp"
#include <algorithm>

namespace EIMStruct{

User::User( uint32_t ID, uint32_t account, std::string& name, std::string& password, 
        uint32_t gender, uint64_t birthday  ) 
    : m_ID( ID ), m_account( account ), m_name( name ), m_password( password ), m_gender( gender ), 
      m_birthday( birthday ), m_socket( nullptr ) {  }

User::~User()
{
    if ( nullptr != m_socket )
    {
        delete m_socket;
    }
}

void User::login() {

}

void User::logout() {
    m_friendList.clear();
    delete m_socket;
    m_socket = nullptr;
}

}
