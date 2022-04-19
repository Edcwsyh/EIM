/*
    > File Name: DBSystemInfo.h
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月18日 星期一 21时54分08秒
*/

#ifndef __DBSYSTEMINFO_EDC__
#define __DBSYSTEMINFO_EDC__

#include "ssqls_header_support.h"
#include "base_user.pb.h"
#include "ss_database.pb.h"
#include <mysql++/ssqls.h>

namespace DB {

// SystemInfo Table
sql_create_3(
    SystemInfo, 1, 3, 
    mysqlpp::sql_bigint_unsigned,   sys_id, 
    mysqlpp::sql_bigint_unsigned,   cur_user_id, 
    mysqlpp::sql_bigint_unsigned,   cur_group_id
);

}

#endif
