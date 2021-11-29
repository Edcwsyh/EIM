/*
    > File Name: Group.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月29日 星期一 20时15分40秒
*/

#include "Group.hpp"

namespace EIMStruct {

inline cs::CSGroupInfo Group::to_protobuf() const {
    cs::CSGroupInfo groupInfo;
    groupInfo.set_account( m_account );
    groupInfo.set_groupname( m_name );
    //处理管理员
    for ( auto admin : m_adminList ) {
        if ( auto memberInfo = groupInfo.add_memberlist(); nullptr != memberInfo ) {
            //TODO 通过找到全局用户列表找到用户
            memberInfo->set_permission( cs::PERMISSION_ADMIN );
        } else {
            EIMLogException( "protobuf", "Failed to build the protocol" );
        }
    }
    //处理群成员
    for ( auto member : m_memberList ) {
        if ( auto memberInfo = groupInfo.add_memberlist(); nullptr != memberInfo ) {
            //TODO 通过找到全局用户列表找到用户
            memberInfo->set_permission( cs::PERMISSION_NORMAL );
        } else {
            EIMLogException( "protobuf", "Failed to build the protocol" );
        }
    }
    return std::move( groupInfo );
}

}
