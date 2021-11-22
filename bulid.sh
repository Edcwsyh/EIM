#!/bin/bash

input=$1

PROJECT_ROOT=.
PROTO_CS_PATH=$PROJECT_ROOT/proto
PROTO_CS_CPP_OUT=$PROJECT_ROOT/proto_cpp

function proto_generate()
{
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

function proto_clear()
{
    rm -rf $PROTO_CS_CPP_OUT/*
    echo -e "\e[1;32mSuccess\e[0m : Clear old protobuf!";
}

function help()
{
    echo "Usage build.sh [option] [param]";
    echo "  --proto                     generate cpp from protobuf";
    echo "  --help                      echo help info";
}

case $input in
    "--proto")
        proto_generate
        ;;
    "--clearproto")
        proto_clear
        ;;
    "--help")
        help
        ;;
    *)
        help
        ;;
esac

