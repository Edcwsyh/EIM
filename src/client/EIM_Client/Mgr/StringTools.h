#ifndef STRINGTOOLS_H
#define STRINGTOOLS_H

#include "Base/Singleton.hpp"
#include <string>
#include <QString>

class StringTools : public Edc::Singleton<StringTools>
{
public:
    StringTools();

    std::string to_string(const QString& str);
    QString to_qstring(const std::string& str);
};

#endif // STRINGTOOLS_H
