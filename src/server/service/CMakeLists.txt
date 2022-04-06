CMAKE_MINIMUM_REQUIRED( VERSION 3.16 )

PROJECT( EIM_Service CXX )

INCLUDE( ../../CMakeDep.cmake )

ADD_COMPILE_OPTIONS ( -std=c++17 )

SET ( CMAKE_CXX_FLAGS "-g -Wunused-result" )
SET ( EXECUTABLE_OUTPUT_PATH ${EXEC_SERVER_DIR} )

INCLUDE_DIRECTORIES( . )
INCLUDE_DIRECTORIES( ./message )
INCLUDE_DIRECTORIES( ./service_framework )
INCLUDE_DIRECTORIES( ./transmission )
INCLUDE_DIRECTORIES( ./system )
INCLUDE_DIRECTORIES( ./struct )
INCLUDE_DIRECTORIES( ../EdcLib )
INCLUDE_DIRECTORIES( ../../proto )
INCLUDE_DIRECTORIES( ../baseserver/framework )
INCLUDE_DIRECTORIES( ../baseserver )


LINK_DIRECTORIES( ${LIB_PUBLIC_DIR} ${LIB_SERVER_DIR} )

AUX_SOURCE_DIRECTORY( ./service_framework SRC_SERVICE_FRAMEWORK )
AUX_SOURCE_DIRECTORY( ./struct SRC_SERVICE_STRUCT )
AUX_SOURCE_DIRECTORY( ./transmission SRC_SERVICE_TRANMISSION )
AUX_SOURCE_DIRECTORY( ./system SRC_SERVICE_SYSTEM )
AUX_SOURCE_DIRECTORY( ./message SRC_SERVICE_MESSAGE )

add_executable( Service.server 
    ServiceMain.cpp
    ${SRC_SERVICE_STRUCT}
    ${SRC_SERVICE_SYSTEM}
    ${SRC_SERVICE_MESSAGE}
    ${SRC_SERVICE_FRAMEWORK}
    ${SRC_SERVICE_TRANMISSION}
)

target_link_libraries( Service.server 
    libbaseserver
    libproto
    libedc
    pthread
    protobuf
    stdc++
)
