#!/bin/bash

input=$1

PROJECT_ROOT=`pwd`
SRC_ROOT=$PROJECT_ROOT/src
PROTO_CS_PATH=$PROJECT_ROOT/proto

#源文件目录
PROTO_CS_CPP_OUT=$SRC_ROOT/proto
PROJECT_SERVER=$PROJECT_ROOT/src/server
SRC_EDCLIB=$PROJECT_SERVER/EdcLib
SRC_BASE_SERVER=$PROJECT_SERVER/base
SRC_DEMO_SERVER=$PROJECT_SERVER/demo

#构建路径
BUILD_BASE=$PROJECT_ROOT/Build
BUILD_ROOT=$BUILD_BASE/build
BUILD_PROTO=$BUILD_ROOT/proto
BUILD_EDCLIB=$BUILD_ROOT/EdcLib
BUILD_SERVER=$BUILD_ROOT/server
BUILD_BASESERVER=$BUILD_ROOT/baseserver
BUILD_DEMO_SERVER=$BUILD_ROOT/demo

function proto_generate() {
    if [ ! -d $PROTO_CS_CPP_OUT ]
    then
        mkdir -p $PROTO_CS_CPP_OUT
        echo -e "\e[1;32mSuccess\e[0m : Cpp path no exits, It was create!";
    else
        proto_clear;
    fi

    echo -e "\e[1;32mSuccess\e[0m : Generate protobuf at `date +"%Y-%m-%H:%M:%S"` ";
    proto_list=`find $PROTO_CS_PATH -name "*.proto"`;
    for file in $proto_list;
    do
        protoc --cpp_out=$PROTO_CS_CPP_OUT/. $file --proto_path=$PROTO_CS_PATH
    done
}

function proto_clear() {
    rm -rf $PROTO_CS_CPP_OUT/*.h
    rm -rf $PROTO_CS_CPP_OUT/*.cc
    echo -e "\e[1;32mSuccess\e[0m : Clear old protobuf!";
}

function proto_make() {
    if [ ! -d $BUILD_PROTO ]
    then
        echo -e "\e[1;32mSuccess\e[0m : Create directory : ${BUILD_PROTO}!";
        mkdir -p $BUILD_PROTO
    fi
    echo -e "\e[1;32mSuccess\e[0m : Start build proto!";
    cd $BUILD_PROTO
    cmake $PROTO_CS_CPP_OUT
    make -j4
    echo -e "\e[1;32mSuccess\e[0m : Build success!";
}

function EdcLib_make() {
    if [ ! -d $BUILD_EDCLIB ]
    then
        echo -e "\e[1;32mSuccess\e[0m : Create directory : ${BUILD_PROTO}!";
        mkdir -p $BUILD_EDCLIB
    fi
    echo -e "\e[1;32mSuccess\e[0m : Start build EdcLib!";
    cd $BUILD_EDCLIB
    cmake $SRC_EDCLIB
    make -j4
    echo -e "\e[1;32mSuccess\e[0m : Build success!";
}

function server_make() {
    proto_make
    EdcLib_make
    baseserver_make
    if [ ! -d $BUILD_SERVER ]
    then
        echo -e "\e[1;32mSuccess\e[0m : Create directory : ${BUILD_SERVER}!";
        mkdir -p $BUILD_SERVER
    fi
    echo -e "\e[1;32mSuccess\e[0m : Start build server!";
    cd $BUILD_SERVER
    cmake $PROJECT_SERVER
    make -j4
    echo -e "\e[1;32mSuccess\e[0m : Build success!";
}

function demoserver_make() {
    proto_make
    EdcLib_make
    baseserver_make
    if [ ! -d $BUILD_DEMO_SERVER ]
    then
        echo -e "\e[1;32mSuccess\e[0m : Create directory : ${BUILD_DEMO_SERVER}!";
        mkdir -p $BUILD_DEMO_SERVER
    fi
    echo -e "\e[1;32mSuccess\e[0m : Start build server!";
    cd $BUILD_DEMO_SERVER
    cmake $SRC_DEMO_SERVER
    make -j4
    echo -e "\e[1;32mSuccess\e[0m : Build success!";
}

function baseserver_make() {
    if [ ! -d $BUILD_BASESERVER ]
    then
        echo -e "\e[1;32mSuccess\e[0m : Create directory : ${BUILD_BASESERVER}!";
        mkdir -p $BUILD_BASESERVER
    fi
    echo -e "\e[1;32mSuccess\e[0m : Start build EdcLib!";
    cd $BUILD_BASESERVER
    cmake $SRC_BASE_SERVER
    make -j4
    echo -e "\e[1;32mSuccess\e[0m : Build success!";
}

function make_clear() {
    if [ ! -d $BUILD_BASE ]
    then
        echo -e "\e[1;31mError\e[0m : The ${BUILD_BASE} no exist!";
    else
        echo -e "\e[1;32mSuccess\e[0m : Clear ${BUILD_BASE}!";
        rm -rf $BUILD_BASE/
    fi

}

function help() {
    echo "Usage $0 [option] [param]";
    echo "  --proto                     generate cpp from protobuf";
    echo "  --clear-proto               clear cpp from protobuf";
    echo "  --make-proto                build protobuf";
    echo "  --make-edclib               build EdcLib";
    echo "  --make-server               build server";
    echo "  --make-baseserver           build baseserver";
    echo "  --make-demoserver           build demo server";
    echo "  --make-clear                clear make file";
    echo "  --help                      echo help info";
}

case $input in
    "--proto")
        proto_generate
        ;;
    "--clear-proto")
        proto_clear
        ;;
    "--help")
        help
        ;;
    "--make-proto")
        proto_make
        ;;
    "--make-edclib")
        EdcLib_make
        ;;
    "--make-server")
        server_make 
        ;;
    "--make-baseserver")
        baseserver_make
        ;;
    "--make-demoserver")
        demoserver_make
        ;;
    "--make-clear")
        make_clear
        ;;
    *)
        help
        ;;
esac

