#ifndef FRIENDREQUESTLISTMGR_H
#define FRIENDREQUESTLISTMGR_H

#include "Base/Singleton.hpp"
#include "User/FriendRequest.h"
#include <unordered_map>

class FriendRequestListMgr : public Edc::Singleton<FriendRequestListMgr>
{
private:
    std::unordered_map<uint64_t, FriendRequest> m_oRequestList;
public:
    FriendRequestListMgr();

    void add_request( FriendRequest&& oRequest ) noexcept;
    void remove_request( uint64_t ullUserID ) noexcept;
    const std::unordered_map<uint64_t, FriendRequest>& get_request_list() { return m_oRequestList; }
};

#endif // FRIENDREQUESTLISTMGR_H
