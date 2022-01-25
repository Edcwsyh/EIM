CMAKE_MINIMUM_REQUIRED( VERSION 3.16 )

PROJECT ( EIM CXX )

ADD_COMPILE_OPTIONS ( -std=c++17 )

INCLUDE( ../../CMakeDep.cmake )

SET( PROJECT_VERSION_MAJOR 0 )
SET( PROJECT_VERSION_MINOR 1 )
SET( CMAKE_CXX_FLAGS "-O2 -g -Wunused-result -pthread" )
SET( EXECUTABLE_OUTPUT_PATH ${EXEC_SERVER_DIR} )

LINK_DIRECTORIES( ${LIB_PUBLIC_DIR} ${LIB_SERVER_DIR} )

INCLUDE_DIRECTORIES( ${PROJECT_SOURCE_DIR}/../EdcLib ) #自写轮子
INCLUDE_DIRECTORIES( ${PROJECT_SOURCE_DIR}/../baseserver/framework ) #基础库
INCLUDE_DIRECTORIES( ../../proto )

add_executable( Demo test2.cpp )

target_link_libraries( Demo 
    libproto
    libedc
    libbaseserver
    pthread
    protobuf
    stdc++
)
