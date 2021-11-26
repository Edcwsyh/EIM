/*
    > File Name: User.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月26日 星期五 17时20分21秒
*/

#include "User.hpp"

namespace EIMStruct{

User::~User()
{
    if ( nullptr != m_socket )
    {
        delete m_socket;
    }
}

}
