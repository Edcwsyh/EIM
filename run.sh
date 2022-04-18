#!/bin/bash

CMD=$1
PARAM=$2

WORD_ROOT=$( dirname $(realpath $0) )
SERVER_BIN_PATH=$WORD_ROOT/Build/output/server/bin
BIN_GLOBAL_SERVER=$SERVER_BIN_PATH/Global.server
BIN_DATABASE_SERVER=$SERVER_BIN_PATH/Database.server
BIN_SERVICE_SERVER=$SERVER_BIN_PATH/Service.server

LOG_START_GLOBAL=/tmp/start_EIM_global.log
LOG_START_DATABASE=/tmp/start_EIM_database.log
LOG_START_SERVICE=/tmp/start_EIM_service.log

LOG_RUNNING_GLOBAL=/tmp/EIM_Global_*
LOG_RUNNING_DATABASE=/tmp/EIM_Database_*
LOG_RUNNING_SERVICE=/tmp/EIM_Service_*

function server_start() {
    SERVER_NAME=$1
    echo -e "\e[1;32mStart\e[0m : start $PARAM";
    case $SERVER_NAME in
        "all")
            nohup $BIN_GLOBAL_SERVER >$LOG_START_GLOBAL 2>&1 &
            sleep 0.3s
            cat $LOG_START_GLOBAL
            echo -e "\e[1;32mSuccess\e[0m : Start Global.server success";
            nohup $BIN_DATABASE_SERVER>$LOG_START_DATABASE 2>&1 &
            sleep 0.3s
            cat $LOG_START_DATABASE
            echo -e "\e[1;32mSuccess\e[0m : Start Database.server success";
            nohup $BIN_SERVICE_SERVER>$LOG_START_SERVICE 2>&1 &
            sleep 0.3s
            cat $LOG_START_SERVICE
            echo -e "\e[1;32mSuccess\e[0m : Start Service.server success";
            ;;
        "global")
            nohup $BIN_GLOBAL_SERVER>/tmp/EIM_Global_start.log 2>&1 &
            cat $LOG_START_GLOBAL
            echo -e "\e[1;32mSuccess\e[0m : Start Global.server success";
            ;;
        "service")
            nohup $BIN_SERVICE_SERVER>/tmp/EIM_Service_start.log 2>&1 &
            cat $LOG_START_SERVICE
            echo -e "\e[1;32mSuccess\e[0m : Start Service.server success";
            ;;
        "database")
            nohup $BIN_DATABASE_SERVER>/tmp/EIM_Database_start.log 2>&1 &
            cat $LOG_START_DATABASE
            echo -e "\e[1;32mSuccess\e[0m : Start Database.server success";
            ;;
        *)
            echo -e "\e[1;31mError\e[0m : There is no such server! server name : $SERVER_NAME";
            ;;
    esac
}

function server_stop() {
    SERVER_NAME=$1
    echo -e "\e[1;32mStart\e[0m : stop $PARAM";
    case $SERVER_NAME in
        "all")
            killall Service.server
            echo -e "\e[1;32mSuccess\e[0m : Stop Global.server success";
            killall Global.server
            echo -e "\e[1;32mSuccess\e[0m : Stop Service.server success";
            killall Database.server
            echo -e "\e[1;32mSuccess\e[0m : Stop Database.server success";
            ;;
        "global")
            killall Global.server
            echo -e "\e[1;32mSuccess\e[0m : Stop Global.server success";
            ;;
        "service")
            killall Service.server
            echo -e "\e[1;32mSuccess\e[0m : Stop Service.server success";
            ;;
        "database")
            killall Database.server
            echo -e "\e[1;32mSuccess\e[0m : Stop Database.server success";
            ;;
        *)
            echo -e "\e[1;31mError\e[0m : There is no such server! server name : $SERVER_NAME";
            ;;
    esac
}

function server_restart() {
    PARAM=$1
    echo -e "\e[1;32mStart\e[0m : restart $PARAM";
    server_stop $PARAM
    server_start $PARAM
}

function clear_log() {
    PARAM=$1
    case $PARAM in
        "all")
            rm $LOG_START_GLOBAL
            rm $LOG_START_DATABASE
            rm $LOG_START_SERVICE
            rm -rf $LOG_RUNNING_GLOBAL
            rm -rf $LOG_RUNNING_DATABASE
            rm -rf $LOG_RUNNING_SERVICE
            ;;
        "service")
            rm $LOG_START_SERVICE
            rm -rf $LOG_RUNNING_SERVICE
            ;;
        "database")
            rm $LOG_START_DATABASE
            rm -rf $LOG_RUNNING_DATABASE
            ;;
        "global")
            rm $LOG_START_GLOBAL
            rm -rf $LOG_RUNNING_GLOBAL
            ;;
    esac
    
}

function run_help() {
    echo "Usage $0 [option] [param]";
    echo "  --start [param]( global/database/service/all )      run server";
    echo "  --stop [param]( global/database/service/all )       stop server";
    echo "  --restart [param]( global/database/service/all )    restart server";
    echo "  --clearlog [param]( global/database/service/all )    clear server log";
    echo "  --help                                              echo help info";
}

case $CMD in
    "--start")
        server_start $PARAM;
        ;;
    "--stop")
        server_stop $PARAM;
        ;;
    "--restart")
        server_restart $PARAM;
        ;;
    "--clearlog")
        clear_log $PARAM;
        ;;
    "--help")
        run_help
        ;;
    *)
        run_help
        ;;
esac

