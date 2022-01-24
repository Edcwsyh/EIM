#定义各模块的构建目录
SET( PROJECT_BUILD_DIR ../../output ) #构建目录

SET( PUBLIC_BUILD_DIR ${PROJECT_BUILD_DIR}/public ) #公共构建目录
SET( SERVER_BUILD_DIR ${PROJECT_BUILD_DIR}/server ) #服务器构建目录
SET( CLIENT_BUILD_DIR ${PROJECT_BUILD_DIR}/client ) #客户端构建目录

SET( LIB_PUBLIC_DIR ${PUBLIC_BUILD_DIR}/lib ) #公用库模块
SET( LIB_SERVER_DIR ${SERVER_BUILD_DIR}/lib ) #服务器库模块
SET( LIB_CLIENT_DIR ${CLIENT_BUILD_DIR}/lib ) #客户端库模块

#可执行文件输出目录
SET( EXEC_SERVER_DIR ${SERVER_BUILD_DIR}/bin )
SET( EXEC_CLIENT_DIR ${CLIENT_BUILD_DIR}/bin )

#公用模块
SET( PROTO_BUILD_DIR ${PUBLIC_BUILD_DIR}/proto ) #协议目录
SET( EDCLIB_BUILD_DIR ${PUBLIC_BUILD_DIR}/EdcLib ) #自写轮子目录

#服务器模块
SET( SERVER_BASE_BUILD_DIR ${SERVER_BUILD_DIR}/base ) #base构建目录


#定义各模块生成的可执行文件\库的名称
#公用模块
SET(LIB_NAME_PROTO proto) #协议
SET(LIB_NAME_EDC edclib) #自写轮子

#服务器模块
SET(LIB_NAME_SERVER_BASE server_base) #服务器基础模块

#导入各模块的静态库文件
#公用模块
ADD_LIBRARY(libproto STATIC IMPORTED) #协议
ADD_LIBRARY(libedc STATIC IMPORTED) #自写轮子

#服务器模块
ADD_LIBRARY(libbaseserver STATIC IMPORTED) #服务器基础模块

#设置具体静态文件路径
#公用模块
SET_PROPERTY( TARGET libproto PROPERTY IMPORTED_LOCATION ${LIB_PUBLIC_DIR}/lib${LIB_NAME_PROTO}.a ) #协议
SET_PROPERTY( TARGET libedc PROPERTY IMPORTED_LOCATION ${LIB_PUBLIC_DIR}/lib${LIB_NAME_EDC}.a ) #自写轮子

#服务器模块
SET_PROPERTY( TARGET libbaseserver PROPERTY IMPORTED_LOCATION ${LIB_SERVER_DIR}/lib${LIB_NAME_SERVER_BASE}.a ) #协议
