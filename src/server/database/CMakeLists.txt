CMAKE_MINIMUM_REQUIRED( VERSION 3.16 )

PROJECT( EIM_Database CXX )

INCLUDE( ../../CMakeDep.cmake )

ADD_COMPILE_OPTIONS ( -std=c++17 )

SET ( CMAKE_CXX_FLAGS "-O2 -g -Wunused-result" )
SET ( EXECUTABLE_OUTPUT_PATH ${EXEC_SERVER_DIR} )

INCLUDE_DIRECTORIES( . )
INCLUDE_DIRECTORIES( ./convert )
INCLUDE_DIRECTORIES( ./dbframework )
INCLUDE_DIRECTORIES( ./transmission )
INCLUDE_DIRECTORIES( ../EdcLib )
INCLUDE_DIRECTORIES( ../../proto )
INCLUDE_DIRECTORIES( ../baseserver/framework )
INCLUDE_DIRECTORIES( ../baseserver )
INCLUDE_DIRECTORIES( /usr/include/mysql )
INCLUDE_DIRECTORIES( /usr/include/mysql++ )


LINK_DIRECTORIES( ${LIB_PUBLIC_DIR} ${LIB_SERVER_DIR} )

AUX_SOURCE_DIRECTORY( ./dbframework SRC_DATABASE_FRAMEWORK )
AUX_SOURCE_DIRECTORY( ./struct SRC_DATABASE_STRUCT )
AUX_SOURCE_DIRECTORY( ./convert SRC_DATABASE_CONVERT )
AUX_SOURCE_DIRECTORY( ./transmission SRC_DATABASE_TRANMISSION )

add_executable( Database.server 
    DatabaseMain.cpp
    ${SRC_DATABASE_STRUCT}
    ${SRC_DATABASE_CONVERT}
    ${SRC_DATABASE_FRAMEWORK}
    ${SRC_DATABASE_TRANMISSION}
)

target_link_libraries( Database.server 
    libbaseserver
    libproto
    libedc
    cryptopp
    mysqlpp
    mysqlclient
    pthread
    protobuf
    stdc++
)
