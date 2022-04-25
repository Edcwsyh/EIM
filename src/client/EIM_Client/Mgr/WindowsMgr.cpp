#include "WindowsMgr.h"
#include "WinLogin/WinLogin.h"
#include "WinLogin/WinRegister.h"
#include "WinChat/WinChat.h"
#include <iostream>

WindowsMgr::WindowsMgr()
{

}

void WindowsMgr::init() {
    // 初始化时打开登录与注册窗口
    open_window(ENM_WIN_LOGIN, std::make_unique<WinLogin>() );
    open_window(ENM_WIN_REGISTER, std::make_unique<WinRegister>() );
    // 展示登录窗口
    show_window(ENM_WIN_LOGIN);
}

void WindowsMgr::show_window(enmWindows uWindowID)
{
    if ( !is_open_window(uWindowID) ) {
        std::cout << "Window not open, window id : " << uWindowID << std::endl;
        return;
    }
    auto& pWindow = m_oWindowList[uWindowID];
    pWindow->show();
}

void WindowsMgr::hide_window(enmWindows uWindowID)
{
    if ( !is_open_window(uWindowID) ) {
        std::cout << "Window not open, window id : " << uWindowID << std::endl;
        return;
    }
    auto& pWindow = m_oWindowList[uWindowID];
    pWindow->show();
}

QWidget& WindowsMgr::open_window(enmWindows uWindowID, std::unique_ptr<QWidget> pWindow)
{
    if ( is_open_window(uWindowID) ) {
        std::cout << "Window is open, window id : " << uWindowID << std::endl;
        return *m_oWindowList[uWindowID];
    }
    // 将窗口对象交由WindosMgr管理
    m_oWindowList[uWindowID] = std::move(pWindow);
    return *m_oWindowList[uWindowID];
}

void WindowsMgr::close_window(enmWindows uWindowID)
{
    if ( !is_open_window(uWindowID) ) {
        std::cout << "Window not open, window id : " << uWindowID << std::endl;
        return;
    }
    // 释放窗口对象
    delete m_oWindowList[uWindowID].release();
}

bool WindowsMgr::is_open_window(enmWindows uWindowID)
{
    if ( id_check(uWindowID) ) {
        return m_oWindowList[uWindowID] != nullptr;
    }
    return false;
}

bool WindowsMgr::id_check(enmWindows uWindowID) const noexcept
{
    if ( uWindowID >= _ENM_WIN_NUM ) {
        qDebug( "Window id to big..., max : %u, input : %u",_ENM_WIN_NUM, uWindowID);
        return false;
    }
    return true;
}
