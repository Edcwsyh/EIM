/*
    > File Name: ExceptionTools.h
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月09日 星期六 14时37分39秒
*/

#ifndef __EXCEPTIONTOOLS_EDC__
#define __EXCEPTIONTOOLS_EDC__

#include "log/LogMgr.hpp"

#define exception_hanle( retcode, code_segment ) { \
    try { \
        retcode = ( code_segment ); \
    } catch ( Edc::BaseException& e ) { \
        __LOG_ERR( "%s", e.get_file().c_str(), e.get_func().c_str(), \
            e.get_line(), e.get_error().c_str() ); \
        retcode = e.get_error_code(); \
    } catch ( std::exception& e ) { \
        LOG_ERR( "System error : %s", e.what() ); \
        retcode = -1; \
    }\
}

#endif
