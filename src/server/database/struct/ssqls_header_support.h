/*
    > File Name: ssqls_header_support.h
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月25日 星期五 15时19分37秒
*/

#ifndef __SSQLS_HEADER_SUPPORT_EDC__
#define __SSQLS_HEADER_SUPPORT_EDC__

//定义该宏避免ssqls定义静态变量
#if !defined( EXPAND_MY_SSQLS_STATICS )

#define MYSQLPP_SSQLS_NO_STATICS

#endif 

#include <mysql++/mysql++.h>
#include <mysql++/ssqls.h>


#endif

