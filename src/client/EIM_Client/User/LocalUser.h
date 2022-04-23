#ifndef LOCALUSER_H
#define LOCALUSER_H

#include "Base/Singleton.hpp"
#include "BaseUser.h"
#include <unordered_map>

class LocalUser : public BaseUser, public Edc::Singleton<LocalUser>
{
private :
    std::unordered_map<uint64_t, BaseUser> m_oFriendList;
public:
    LocalUser();
    virtual ~LocalUser() override = default;

    BaseUser* get_friend_by_id( uint64_t ullUserID );
    void add_firend(BaseUser&& oFriend);
    void clear_data();
};

inline void LocalUser::clear_data() {
    m_oFriendList.clear();
    m_name.clear();
    m_account.clear();
    m_ullUserID = 0;
    m_oChatHistory.clear();
}

#endif // LOCALUSER_H
