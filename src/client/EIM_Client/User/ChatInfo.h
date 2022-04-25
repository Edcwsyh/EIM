#ifndef CHATINFO_H
#define CHATINFO_H

#include <cstdint>
#include <string>

class ChatInfo
{
public :
    static constexpr uint32_t BUFFER_SIZE = 32768;
private:
    uint64_t m_ullTime;
    std::string m_content;
    std::string m_username;
public:
    ChatInfo( uint64_t ullTime, const std::string& content, const std::string& username ) :m_ullTime(ullTime), m_content( content ), m_username( username ) { }
    ~ChatInfo() = default;

    std::string to_string() const noexcept;
};

#endif // CHATINFO_H
