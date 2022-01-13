CMAKE_MINIMUM_REQUIRED( VERSION 3.16 )

PROJECT ( EIM CXX )

ADD_COMPILE_OPTIONS ( -std=c++17 )

SET( PROJECT_VERSION_MAJOR 0 )
SET( PROJECT_VERSION_MINOR 1 )
SET ( CMAKE_CXX_FLAGS "-O2 -Wunused-result" )

INCLUDE_DIRECTORIES( ${PROJECT_SOURCE_DIR}/EdcLib ) #自写轮子
#INCLUDE_DIRECTORIES( ${PROJECT_SOURCE_DIR}/thread )  #多线程相关

add_subdirectory( EdcLib )
#add_subdirectory( thread )

add_executable( Demo test.cpp )

find_package( Threads )

target_link_libraries( Demo Edc_libNetwork Edc_libThreadPool ${CMAKE_THREAD_LIBS_INIT} )
