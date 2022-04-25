#include "Mgr/StringTools.h"

StringTools::StringTools()
{

}

std::string StringTools::to_string(const QString &str)
{
    return (const char *)str.toLocal8Bit();
}

QString StringTools::to_qstring(const std::string &str)
{
    return QString::fromLocal8Bit(str.c_str());
}
