#ifndef RULESMGR_H
#define RULESMGR_H

#include "Base/Singleton.hpp"
#include <QString>

class RulesMgr : public  Edc::Singleton<RulesMgr>
{
public:
    static constexpr const char* PASSWORD_REGULAR = "[a-zA-Z0-9_]{5,21}";
    static constexpr const char* USERNAME_REGULAR = "[a-zA-Z][a-zA-Z0-9_]{3,16}";
public:
    RulesMgr();
    ~RulesMgr() = default;

    bool check_password( const char* str);
    bool check_username( const char* str );
private:
    bool check_string(const char* str, const char*);
};

inline bool RulesMgr::check_password(const char* str) {
    return check_string(str, PASSWORD_REGULAR);
}
inline bool RulesMgr::check_username(const char* str) {
    return check_string(str, USERNAME_REGULAR);
}

#endif // RULESMGR_H
