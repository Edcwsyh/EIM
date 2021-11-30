/*
    > File Name: Group.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月29日 星期一 16时09分49秒
*/

#ifndef __GROUP_EDC__
#define __GROUP_EDC__

#include "cs_group.pb.h"
#include <EIMException.hpp>
#include <algorithm>
#include <cstdint>
#include <netinet/in.h>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace EIMStruct{

class User;

class Group{
//Member Variables
private:
    uint32_t m_ID;
    //群名称
    std::string m_name;
    //群号
    uint64_t m_account;
    //群聊人数
    uint16_t m_people;
    //群主账号
    uint16_t m_masterAccount;
    //管理员数据
    std::vector<uint32_t> m_adminList;
    //群成员数据
    std::unordered_set<uint32_t> m_memberList;
    

    
//Static Member Variables
private:
    
//Member Function
public:
    Group();
    Group( uint32_t ID, std::string_view name, uint64_t account, uint16_t people );
    ~Group();

    const std::vector<uint32_t>& get_admin_list() const noexcept { return m_adminList; }
    std::vector<uint32_t>& get_admin_list() noexcept { return m_adminList; }

    const std::unordered_set<uint32_t>& get_member_list() const noexcept { return m_memberList; }
    std::unordered_set<uint32_t>& get_member_list() noexcept { return m_memberList; }

    void set_admin_list( std::vector<uint32_t>&& adminList ) { m_adminList = std::move( adminList ); }
    void set_member_list( std::unordered_set<uint32_t>&& memberList ) { m_memberList = std::move( memberList ); };

    cs::CSGroupInfo to_protobuf() const;
    void to_protobuf( cs::CSGroupInfo& groupInfo ) const;
//Static Member Function
public:
    
};

inline cs::CSGroupInfo Group::to_protobuf() const {
    cs::CSGroupInfo groupInfo;
    to_protobuf( groupInfo );
    return std::move( groupInfo );
}

}
#endif
