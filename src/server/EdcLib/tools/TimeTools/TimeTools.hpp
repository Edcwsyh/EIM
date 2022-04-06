/*
    > File Name: TimeTools.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月21日 星期一 14时11分13秒
*/

#ifndef __TIMETOOLS_EDC__
#define __TIMETOOLS_EDC__

#include "base/Singleton.hpp"
#include <cstdio>
#include <ctime>
#include <string>

namespace Edc {

class TimeTools : public Singleton<TimeTools> {
//Constant
public:
    constexpr static time_t FIX_TIME_BEIJING = 28800; //北京时间

private:
    time_t m_oTimeFixVal; //时间修正值

public:
    TimeTools() : m_oTimeFixVal( FIX_TIME_BEIJING ) {  };
    explicit TimeTools( const TimeTools& ) = delete;
    explicit TimeTools( TimeTools&& ) = delete;
    ~TimeTools() = default;
    TimeTools& operator=( const TimeTools& ) = delete;
    TimeTools& operator=( TimeTools&& ) = delete;

    /**
     * @description strfmttime 将时间戳转化为固定格式( 该函数保证线程安全 )
     *
     * @param timestamp 需要转化的时间戳
     *
     * @return 
     */
    inline std::string strfmttime_safe( time_t timestamp = ::time(0), const char* fmt = "%Y-%m-%d %H:%M:%S" ) {
        char buffer[BUFSIZ];
        ::tm oTimeTmp;
        timestamp += m_oTimeFixVal;
        ::gmtime_r( &timestamp, &oTimeTmp );
        ::strftime( buffer, BUFSIZ, fmt, &oTimeTmp );
        return buffer;
    }

    //效率最高，线程不安全
    const char* _strfmttime( time_t timestamp = ::time(0), const char* fmt = "%Y-%m-%d %H:%M:%S" );

    inline std::string strfmttime( time_t timestamp = ::time(0), const char* fmt = "%Y-%m-%d %H:%M:%S" ) {
        return _strfmttime( timestamp, fmt );
    }

};

}
#endif
