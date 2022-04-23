#ifndef FRIENDREQUEST_H
#define FRIENDREQUEST_H

#include "BaseUser.h"

class FriendRequest : public BaseUser
{
private:
    std::string m_verifyInfo;
public:
    FriendRequest() = default;
    FriendRequest( FriendRequest&& ) = default;
    FriendRequest& operator=(FriendRequest&&) = default;
    virtual ~FriendRequest() override = default;

    void set_verifyInfo( const std::string& verifyInfo ) { m_verifyInfo = verifyInfo;}
    const std::string& get_verifyInfo() const noexcept { return m_verifyInfo; }
};

#endif // FRIENDREQUEST_H
