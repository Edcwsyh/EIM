cmake_minimum_required(VERSION 3.5)

project(EIM_Client VERSION 0.1 LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(PROTOBUF_LIB_PATH G:/project/qt/EIM/src/client/EIM_Client/Depend/protobuf/lib)

INCLUDE(../../CMakeDep.cmake)

INCLUDE_DIRECTORIES(./WinLogin) #登录注册界面
INCLUDE_DIRECTORIES(./Mgr)
INCLUDE_DIRECTORIES(./Base)
INCLUDE_DIRECTORIES(../../proto)
INCLUDE_DIRECTORIES(./Depend/protobuf/include) #protobuf依赖


find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Qt6 COMPONENTS Network REQUIRED)
find_package(Qt6 COMPONENTS Gui REQUIRED)
find_package(Qt6 COMPONENTS Sql REQUIRED)
find_package(Qt6 COMPONENTS Core5Compat REQUIRED)
find_package(Threads)

file(GLOB EIM_CLIENT_WIN_LOGIN ./WinLogin/*.hpp ./WinLogin/*.cpp ./WinLogin/*.h ./WinLogin/*.ui ) #登录模块
file(GLOB EIM_CLIENT_MGR ./Mgr/*.hpp ./Mgr/*.cpp ./Mgr/*.h ) #Mgr模块
file(GLOB EIM_CLIENT_BASE ./Base/*.hpp ./Base/*.cpp ./Base/*.h ) #Base模块
file(GLOB EIM_CLIENT_PROTO ../../proto/*.h ../../proto/*.cc ) #Protobuf模块
#file(GLOB EIM_CLIENT_WIN_EXTERNAL ./external/*.hpp ./external/*.cpp ./external/*.h ./external/*.ui ) #外部模块

set(PROJECT_SOURCES
        main.cpp
        ${EIM_CLIENT_PROTO}
        ${EIM_CLIENT_BASE}
        ${EIM_CLIENT_WIN_LOGIN}
        ${EIM_CLIENT_MGR}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(EIM_Client
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET EIM_Client APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(EIM_Client SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(EIM_Client
            ${PROJECT_SOURCES}
        )
    endif()
endif()

add_library(libprotobuf STATIC IMPORTED)
set_target_properties(libprotobuf PROPERTIES IMPORTED_LOCATION ${PROTOBUF_LIB_PATH}/libprotobuf.lib)
target_link_libraries(EIM_Client PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt6::Network Qt6::Gui Qt6::Sql Qt6::Core5Compat  )
target_link_libraries(EIM_Client libprotobuf)

set_target_properties(EIM_Client PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER my.example.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(EIM_Client)
endif()
