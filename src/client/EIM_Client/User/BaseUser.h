#ifndef BASEUSER_H
#define BASEUSER_H

#include <cstdint>
#include <string>
#include "base_user_message.pb.h"
#include "base_user.pb.h"
#include "ChatInfo.h"

class BaseUser
{
protected:
    uint64_t m_ullUserID;
    std::string m_account;
    std::string m_name;
    std::vector<ChatInfo> m_oChatHistory;

    uint64_t m_ullBithday;
    uint8_t m_uGender;

public:
    BaseUser() = default;
    BaseUser(BaseUser&&) = default;
    BaseUser& operator=(BaseUser&&) = default;
    virtual ~BaseUser() = default;

    uint64_t get_user_id() const noexcept { return m_ullUserID;}
    const std::string& get_account() const noexcept { return m_account; }
    const std::string& get_name() const noexcept { return m_name;}
    uint64_t get_birthday() const noexcept { return m_ullBithday; }
    uint8_t get_gender() const noexcept { return m_uGender; }

    void set_user_id(uint64_t ullUserID) noexcept { m_ullUserID = ullUserID; }
    void set_account( const std::string& account ) noexcept { m_account = account; }
    void set_name(const std::string& name) noexcept { m_name = name;}
    void set_birthday( uint64_t ullBirthday ) { m_ullBithday = ullBirthday; }
    void set_gender( uint8_t uGender ) { m_uGender = uGender; }

    void add_chat_history( const ChatInfo& oChatInfo ) { m_oChatHistory.push_back(oChatInfo); }
    const std::vector<ChatInfo>& get_chat_history() const noexcept { return m_oChatHistory; }

    virtual void from_protobuf(const baseproto::UserInfo& oPBUser);
    virtual void to_protobuf(baseproto::UserInfo& oPBUser);
};

#endif // BASEUSER_H
