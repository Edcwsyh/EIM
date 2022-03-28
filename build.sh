#!/bin/bash

input=$1

PROJECT_ROOT=$( dirname $(realpath $0) )
SRC_ROOT=$PROJECT_ROOT/src
PROTO_CS_PATH=$PROJECT_ROOT/proto

#源文件目录
PROTO_CS_CPP_OUT=$SRC_ROOT/proto
PROJECT_SERVER=$PROJECT_ROOT/src/server
SRC_EDCLIB=$PROJECT_SERVER/EdcLib
SRC_BASE_SERVER=$PROJECT_SERVER/baseserver
SRC_DEMO_SERVER=$PROJECT_SERVER/demo     #demo目录
SRC_GLOBAL=$PROJECT_SERVER/global #Global进程所在目录
SRC_DATABASE=$PROJECT_SERVER/database #Database进程所在目录

#构建路径
BUILD_BASE=$PROJECT_ROOT/Build
BUILD_ROOT=$BUILD_BASE/build
BUILD_PROTO=$BUILD_ROOT/proto
BUILD_EDCLIB=$BUILD_ROOT/EdcLib
BUILD_SERVER=$BUILD_ROOT/server
BUILD_BASESERVER=$BUILD_ROOT/baseserver
BUILD_DEMO_SERVER=$BUILD_ROOT/demo
BUILD_GLOBAL=$BUILD_ROOT/global
BUILD_DATABASE=$BUILD_ROOT/database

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

#param : build_path : 构建路径
#        src_path : 源代码路径
function project_build() {
    build_path=$1;
    src_path=$2;
    if [ ! -d $build_path ]
    then
        echo -e "\e[1;32mSuccess\e[0m : Create directory : ${build_path}!";
        mkdir -p $build_path
    fi
    echo -e "\e[1;32mSuccess\e[0m : Start build $src_path!";
    cd $build_path
    cmake $src_path
    make -j8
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

function build_all_base() {
    project_build $BUILD_PROTO $PROTO_CS_CPP_OUT
    project_build $BUILD_EDCLIB $SRC_EDCLIB
    project_build $BUILD_BASESERVER $SRC_BASE_SERVER
}

function help() {
    echo "Usage $0 [option] [param]";
    echo "  --proto                     generate cpp from protobuf";
    echo "  --clear-proto               clear cpp from protobuf";
    echo "  --make-proto                build protobuf";
    echo "  --make-edclib               build EdcLib";
    echo "  --make-baseserver           build baseserver";
    echo "  --make-demo                 build demo server";
    echo "  --make-global               build global server";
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
        project_build $BUILD_PROTO $PROTO_CS_CPP_OUT
        ;;
    "--make-edclib")
        project_build $BUILD_EDCLIB $SRC_EDCLIB
        ;;
    "--make-baseserver")
        project_build $BUILD_BASESERVER $SRC_BASE_SERVER
        ;;
    "--make-demo")
        build_all_base
        project_build $BUILD_DEMO_SERVER $SRC_DEMO_SERVER
        ;;
    "--make-global")
        build_all_base
        project_build $BUILD_GLOBAL $SRC_GLOBAL
        ;;
    "--make-database")
        build_all_base
        project_build $BUILD_DATABASE $SRC_DATABASE
        ;;
    "--make-all")
        build_all_base
        project_build $BUILD_GLOBAL $SRC_GLOBAL
        project_build $BUILD_DATABASE $SRC_DATABASE
        ;;
    "--make-clear")
        make_clear
        ;;
    *)
        help
        ;;
esac

