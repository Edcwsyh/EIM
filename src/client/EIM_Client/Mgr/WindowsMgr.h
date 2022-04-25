#ifndef WINDOWSMGR_H
#define WINDOWSMGR_H

#include <array>
#include <memory>
#include <QWidget>
#include "Base/Singleton.hpp"

class WinLogin;
class WinRegister;

class WindowsMgr : public Edc::Singleton<WindowsMgr>
{
public:
    enum enmWindows{
        ENM_WIN_LOGIN = 0, //登录页面
        ENM_WIN_REGISTER,  //注册页面
        ENM_WIN_CHAT,  		//聊天页面
        ENM_WIN_SEARCH,     //查找用户页面
        ENM_WIN_FRIEND_REQUEST, //好友请求窗口
        _ENM_WIN_NUM,       //窗口总数量
    };
private:
    std::array<std::unique_ptr<QWidget>, _ENM_WIN_NUM> m_oWindowList;

public:
    WindowsMgr();

    void init(); //初始化

    void show_window(enmWindows uWindowID); //显示某个窗口
    void hide_window(enmWindows uWindowID); //隐藏某个窗口
    QWidget& open_window(enmWindows uWindowID, std::unique_ptr<QWidget> pWindow); //打开某个窗口 - 返回已打开的窗口对象
    void close_window(enmWindows uWindowID); //关闭某个窗口

    bool is_open_window(enmWindows uWindowID); //判断窗口是否开启

    QWidget* get_window( enmWindows uWindowID ) const noexcept;

private:
    bool id_check(enmWindows uWindowID) const noexcept ; //检测ID是否合法
};

inline QWidget* WindowsMgr::get_window( enmWindows uWindowID ) const noexcept {
    if ( !id_check(uWindowID) ) {
        return nullptr;
    }
    return m_oWindowList[uWindowID].get();
}

#endif // WINDOWSMGR_H
