/*
    > File Name: TimeTools.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月21日 星期一 18时07分31秒
*/

#include "TimeTools.hpp"


namespace Edc {

const char* TimeTools::_strfmttime( time_t timestamp, const char* fmt ) {
    static char buffer[BUFSIZ];
    ::tm oTimeTmp;
    timestamp += m_oTimeFixVal;
    ::gmtime_r( &timestamp, &oTimeTmp );
    ::strftime( buffer, BUFSIZ, fmt, &oTimeTmp );
    return buffer;
}

}

