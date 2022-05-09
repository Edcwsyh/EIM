QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Mgr/ErrorInfoMgr.cpp \
    Mgr/MessageMgr.cpp \
    Mgr/RulesMgr.cpp \
    Mgr/SeqIDMgr.cpp \
    UI/UpdatePassword.cpp \
    UI/UserItem.cpp \
    User/BaseUser.cpp \
    User/ChatInfo.cpp \
    User/FriendRequestListMgr.cpp \
    User/LocalUser.cpp \
    WinChat/ChatMessageMgr.cpp \
    WinChat/WinChat.cpp \
    WinChat/WinFriendRequestList.cpp \
    WinChat/WinSearch.cpp \
    WinLogin/LoginMessageHandler.cpp \
    WinUser/FriendMessageMgr.cpp \
    WinUser/WinFriendRequest.cpp \
    WinUser/WinFriendVerify.cpp \
    WinUser/WinUserInfo.cpp \
    main.cpp \
    ./WinLogin/WinLogin.cpp \
    ./WinLogin/WinRegister.cpp \
    ./Mgr/StringTools.cpp \
    ./Mgr/WindowsMgr.cpp \
    ../../proto/base_user.pb.cc \
    ../../proto/base_user_message.pb.cc \
    ../../proto/base_message.pb.cc \
    ../../proto/cs_chat.pb.cc \
    ../../proto/cs_enum.pb.cc \
    ../../proto/cs_group.pb.cc \
    ../../proto/cs_login.pb.cc \
    ../../proto/cs_friend.pb.cc \

HEADERS += \
    ./Base/Singleton.hpp \
    ./Mgr/WindowsMgr.h \
    ./Mgr/StringTools.h \
    ./WinLogin/WinLogin.h\
    ./WinLogin/WinRegister.h \
    ../../proto/base_user.pb.h \
    ../../proto/base_user_message.pb.h \
    ../../proto/base_message.pb.h \
    ../../proto/cs_chat.pb.h \
    ../../proto/cs_enum.pb.h \
    ../../proto/cs_group.pb.h \
    ../../proto/cs_login.pb.h \
    ../../proto/cs_friend.pb.h \
    Mgr/ErrorInfoMgr.h \
    Mgr/MessageMgr.h \
    Mgr/RulesMgr.h \
    Mgr/SeqIDMgr.h \
    UI/UpdatePassword.h \
    UI/UserItem.h \
    User/BaseUser.h \
    User/ChatInfo.h \
    User/FriendRequest.h \
    User/FriendRequestListMgr.h \
    User/LocalUser.h \
    WinChat/ChatMessageMgr.h \
    WinChat/WinChat.h \
    WinChat/WinFriendRequestList.h \
    WinChat/WinSearch.h \
    WinLogin/LoginMessageHandler.h \
    WinUser/FriendMessageMgr.h \
    WinUser/WinFriendRequest.h \
    WinUser/WinFriendVerify.h \
    WinUser/WinUserInfo.h

QT += network

FORMS += \
   ./WinLogin/WinLogin.ui \
   UI/UpdatePassword.ui \
   UI/UserItem.ui \
   WinChat/WinChat.ui \
   ./WinLogin/WinRegister.ui \
   WinChat/WinFriendRequestList.ui \
   WinChat/WinSearch.ui \
   WinUser/WinFriendRequest.ui \
   WinUser/WinFriendVerify.ui \
   WinUser/WinUserInfo.ui

INCLUDEPATH += ../../proto

DEFINES += PROTOBUF_USE_DLLS
DESTDIR = $$PWD/../bin

LIBS += $$PWD/Depend/protobuf/lib/libprotobuf.a

INCLUDEPATH += $$PWD/Depend/protobuf/include
DEPENDPATH += $$PWD/Depend/protobuf/include
