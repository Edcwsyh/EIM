#include "ChatInfo.h"
#include <QDateTime>

std::string ChatInfo::to_string() const noexcept
{
    char buffer[BUFFER_SIZE];
    std::string sTime = QDateTime::fromSecsSinceEpoch(qint64(m_ullTime)).toString("yyyy-MM-dd hh:mm:ss").toStdString();
    snprintf(buffer, BUFFER_SIZE, "[%s] [%s]\n%s\n", m_username.c_str(), sTime.c_str(), m_content.c_str() );
    return buffer;
}
