CMAKE_MINIMUM_REQUIRED( VERSION 3.16 )

PROJECT( EIM_Global CXX )

INCLUDE( ../../CMakeDep.cmake )

ADD_COMPILE_OPTIONS ( -std=c++17 )

SET ( CMAKE_CXX_FLAGS "-g -Wunused-result" )
SET ( EXECUTABLE_OUTPUT_PATH ${EXEC_SERVER_DIR} )

INCLUDE_DIRECTORIES( . )
INCLUDE_DIRECTORIES( ../EdcLib )
INCLUDE_DIRECTORIES( ../../proto )
INCLUDE_DIRECTORIES( ../baseserver/framework )
INCLUDE_DIRECTORIES( ../baseserver/user )
INCLUDE_DIRECTORIES( ../baseserver/server )
INCLUDE_DIRECTORIES( ../baseserver/database )
INCLUDE_DIRECTORIES( ../baseserver/init )


LINK_DIRECTORIES( ${LIB_PUBLIC_DIR} ${LIB_SERVER_DIR} )

AUX_SOURCE_DIRECTORY( ./database SRC_GLOBAL_DATABASE )
AUX_SOURCE_DIRECTORY( ./user SRC_GLOBAL_USER )
AUX_SOURCE_DIRECTORY( ./server SRC_GLOBAL_SERVER )
AUX_SOURCE_DIRECTORY( ./login SRC_GLOBAL_LOGIN )
AUX_SOURCE_DIRECTORY( ./framework SRC_GLOBAL_FRAMEWORK )
AUX_SOURCE_DIRECTORY( ./service SRC_GLOBAL_SERVICE )

add_executable( Global.server 
    main.cpp
    ${SRC_GLOBAL_FRAMEWORK}
    ${SRC_GLOBAL_LOGIN}
    ${SRC_GLOBAL_SERVER}
    ${SRC_GLOBAL_USER}
    ${SRC_GLOBAL_DATABASE}
    ${SRC_GLOBAL_SERVICE}
)

target_link_libraries( Global.server 
    libbaseserver
    libproto
    libedc
    cryptopp
    pthread
    protobuf
    stdc++
)
