#include "RulesMgr.h"
#include <regex>>

RulesMgr::RulesMgr()
{

}

bool RulesMgr::check_string(const char* str, const char* reg)
{
    std::regex oRegex(reg);
    if ( !std::regex_match(str,oRegex) ) {
        qDebug("No match. Input : %s, rules : %s", str, reg);
        return false;
    }
    return true;
}
