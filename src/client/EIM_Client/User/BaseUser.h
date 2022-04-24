#ifndef BASEUSER_H
#define BASEUSER_H

#include <cstdint>
#include <string>
#include "base_user_message.pb.h"
#include "base_user.pb.h"

class BaseUser
{
protected:
    uint64_t m_ullUserID;
    std::string m_account;
    std::string m_name;
    std::vector<baseproto::UserMessage> m_oChatHistory;

public:
    BaseUser() = default;
    BaseUser(BaseUser&&) = default;
    BaseUser& operator=(BaseUser&&) = default;
    virtual ~BaseUser() = default;

    uint64_t get_user_id() const noexcept { return m_ullUserID;}
    const std::string& get_account() const noexcept { return m_account; }
    const std::string& get_name() const noexcept { return m_name;}

    void set_user_id(uint64_t ullUserID) noexcept { m_ullUserID = ullUserID; }
    void set_account( const std::string& account ) noexcept { m_account = account; }
    void set_name(const std::string& name) noexcept { m_name = name;}

    void add_chat_history( const baseproto::UserMessage& oChatInfo ) { m_oChatHistory.push_back(oChatInfo); }
    const std::vector<baseproto::UserMessage>& get_chat_history() const noexcept { return m_oChatHistory; }

    virtual void from_protobuf(const baseproto::UserInfo& oPBUser);
    virtual void to_protobuf(baseproto::UserInfo& oPBUser);
};

#endif // BASEUSER_H
