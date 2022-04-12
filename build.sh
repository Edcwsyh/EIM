#!/bin/bash

input=$1

PROJECT_ROOT=$( dirname $(realpath $0) )
SRC_ROOT=$PROJECT_ROOT/src
PROTO_PATH=$PROJECT_ROOT/proto

#源文件目录
PROTO_CPP_OUT=$SRC_ROOT/proto #proto生成的C++目录
PROTO_LAST_GENERATE_TIME=$PROTO_CPP_OUT/.last_generate_time.tmp #protobuf最后一次生成的时间
PROJECT_SERVER=$PROJECT_ROOT/src/server #服务器源文件目录
PROJECT_CLIENT=$PROJECT_ROOT/src/client #客户端源文件目录
PROTO_PYTHON_OUT=$PROJECT_CLIENT/proto #proto生成的python目录
SRC_EDCLIB=$PROJECT_SERVER/EdcLib #EdcLib库
SRC_BASE_SERVER=$PROJECT_SERVER/baseserver #baseserver基础库
SRC_DEMO_SERVER=$PROJECT_SERVER/demo     #demo目录
SRC_GLOBAL=$PROJECT_SERVER/global #Global进程所在目录
SRC_DATABASE=$PROJECT_SERVER/database #Database进程所在目录
SRC_SERVICE=$PROJECT_SERVER/service #Database进程所在目录

CLIENT_UI=$PROJECT_CLIENT/UI #客户端UI路径
CLIENT_UI_PYTHON=$PROJECT_CLIENT/PyUI #客户端UI生成的Python代码路径
UI_LAST_GENERATE_TIME=$CLIENT_UI_PYTHON/.last_generate_time.tmp #UI最后一次生成的的时间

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
BUILD_SERVICE=$BUILD_ROOT/service

#生成python UI代码
function python_ui_generate() {
    last_generate_time=0;
    if [ ! -d $CLIENT_UI_PYTHON ]
    then
        mkdir -p $CLIENT_UI_PYTHON
        echo -e "\e[1;32mSuccess\e[0m : Client UI path no exits, It was create!";
    elif [ -f $UI_LAST_GENERATE_TIME ]
    then
        last_generate_time=$(cat $UI_LAST_GENERATE_TIME)
        echo -e "\e[1;32mSuccess\e[0m : Last generate ui at `date -d @$last_generate_time +"%Y-%m-%d %H:%M:%S"` ";
    fi
    echo -e "\e[1;32mSuccess\e[0m : Generate UI at `date +"%Y-%m-%d %H:%M:%S"` ";
    ui_list=`find $CLIENT_UI -name "*.ui"`; #读取所有的ui文件
    generate_file_num=0;
    for file in $ui_list;
    do
        #读取文件最后修改时间
        last_modify_time=`stat -c %Y  $file`
        if [ $last_modify_time -gt $last_generate_time ]
        then
            #echo "generate file : ${file}"
            #将UI文件转化为python代码
            file_basename=$(basename $file .ui) #提取文件名(去除后缀)
            pyuic5 $file -o $CLIENT_UI_PYTHON/$file_basename.py #将UI文件转化为python文件
            generate_file_num=$[$generate_file_num+1];
        #else
            #echo "no need generate ${file}"
        fi
    done
    last_generate_time=`date '+%s'`; #当前时间戳
    echo $last_generate_time > $UI_LAST_GENERATE_TIME
    echo -e "\e[1;32mSuccess\e[0m : The generation is complete. Generate file num : $generate_file_num";
}

function python_ui_clear() {
    rm -rf $CLIENT_UI_PYTHON/*.py
    rm -rf $UI_LAST_GENERATE_TIME
    echo -e "\e[1;32mSuccess\e[0m : Clear old ui file!";
}

#生成c++ protobuf文件
function proto_generate() {
    last_generate_time=0; #上一次生成proto的时间戳
    if [ ! -d $PROTO_CPP_OUT ] #判断是否存在C++目录
    then
        mkdir -p $PROTO_CPP_OUT
        echo -e "\e[1;32mSuccess\e[0m : Cpp path no exits, It was create!";
    elif [ -f $PROTO_LAST_GENERATE_TIME ]
    then
        last_generate_time=$(cat $PROTO_LAST_GENERATE_TIME)
        echo -e "\e[1;32mSuccess\e[0m : Last generate protobuf at `date -d @$last_generate_time +"%Y-%m-%d %H:%M:%S"` ";
    fi

    if [ ! -d $PROTO_PYTHON_OUT ] #判断是否存在python目录
    then
        mkdir -p $PROTO_PYTHON_OUT
        echo -e "\e[1;32mSuccess\e[0m : Python path no exits, It was create!";
    fi

    echo -e "\e[1;32mSuccess\e[0m : Generate protobuf at `date +"%Y-%m-%d %H:%M:%S"` ";
    proto_list=`find $PROTO_PATH -name "*.proto"`; #读取所有的proto文件
    generate_file_num=0;
    for file in $proto_list;
    do
        #读取文件最后修改时间
        last_modify_time=`stat -c %Y  $file`
        if [ $last_modify_time -gt $last_generate_time ]
        then
            #echo "generate file : ${file}"
            #生成C++代码
            protoc --cpp_out=$PROTO_CPP_OUT/. $file --proto_path=$PROTO_PATH
            #生成Python代码
            protoc --python_out=$PROTO_PYTHON_OUT/. $file --proto_path=$PROTO_PATH
            generate_file_num=$[$generate_file_num+2];
        #else
            #echo "no need generate ${file}"
        fi
    done
    last_generate_time=`date '+%s'`; #当前时间戳
    echo $last_generate_time > $PROTO_LAST_GENERATE_TIME
    echo -e "\e[1;32mSuccess\e[0m : The generation is complete. Generate file num : $generate_file_num";
}

#清空C++ protobuf文件
function proto_clear() {
    rm -rf $PROTO_CS_CPP_OUT/*.h
    rm -rf $PROTO_CS_CPP_OUT/*.cc
    rm $PROTO_LAST_GENERATE_TIME
    echo -e "\e[1;32mSuccess\e[0m : Clear old protobuf!";
}

function dep_install_apt() {
    sudo apt install cmake gcc g++ protobuf-compiler libprotobuf-dev
    libmysql++-*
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
    proto_generate
    project_build $BUILD_PROTO $PROTO_CS_CPP_OUT
    project_build $BUILD_EDCLIB $SRC_EDCLIB
    project_build $BUILD_BASESERVER $SRC_BASE_SERVER
}

function help() {
    echo "Usage $0 [option] [param]";
    echo "  --proto                     generate cpp from protobuf";
    echo "  --reproto                   regenerate cpp from protobuf";
    echo "  --proto-clear               clear cpp from protobuf";
    echo "  --make-proto                build protobuf";
    echo "  --make-edclib               build EdcLib";
    echo "  --make-baseserver           build baseserver";
    echo "  --make-global               build global server";
    echo "  --make-database             build database server";
    echo "  --make-service              build service server";
    echo "  --make-all                  build global, database and service server";
    echo "  --make-clear                clear build file";
    echo "  --help                      echo help info";
}

case $input in
    "--proto")
        proto_generate
        ;;
    "--reproto")
        proto_clear
        proto_generate
        ;;
    "--proto-clear")
        proto_clear
        ;;
    "--ui")
        python_ui_generate
        ;;
    "--ui-clear")
        python_ui_clear
        ;;
    "--re-ui")
        python_ui_clear
        python_ui_generate
        ;;
    "--help")
        help
        ;;
    "--make-proto")
        proto_generate
        project_build $BUILD_PROTO $PROTO_CS_CPP_OUT
        ;;
    "--make-edclib")
        project_build $BUILD_EDCLIB $SRC_EDCLIB
        ;;
    "--make-baseserver")
        proto_generate
        project_build $BUILD_BASESERVER $SRC_BASE_SERVER
        ;;
    "--make-global")
        build_all_base
        project_build $BUILD_GLOBAL $SRC_GLOBAL
        ;;
    "--make-database")
        build_all_base
        project_build $BUILD_DATABASE $SRC_DATABASE
        ;;
    "--make-service")
        build_all_base
        project_build $BUILD_SERVICE $SRC_SERVICE
        ;;
    "--make-all")
        build_all_base
        project_build $BUILD_GLOBAL $SRC_GLOBAL
        project_build $BUILD_DATABASE $SRC_DATABASE
        project_build $BUILD_SERVICE $SRC_SERVICE
        ;;
    "--make-clear")
        make_clear
        ;;
    *)
        help
        ;;
esac

