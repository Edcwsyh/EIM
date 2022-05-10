#ifndef ERRORINFOMGR_H
#define ERRORINFOMGR_H

#include <QMessageBox>
#include <QWidget>
#include "Base/Singleton.hpp"


class ErrorInfoMgr : public Edc::Singleton<ErrorInfoMgr>
{
//type
private:
    struct ErrorMap {
        const char* m_error_window;
        const char* m_error_info;

        ErrorMap(const char* errorWindow, const char* errorInfo) : m_error_window(errorWindow), m_error_info( errorInfo ) { }
    };
private:
    std::unordered_map<int32_t, ErrorMap> m_oErrorMap {
        { 100000, ErrorMap( "注册失败", "用户名已存在" ) },
        { 100001, ErrorMap( "登录失败", "用户名或密码错误" ) },
        { 100002, ErrorMap( "登录失败", "用户名或密码错误" ) },
        { 220001, ErrorMap( "添加失败", "对方已经是好友了" ) },
        { 220002, ErrorMap( "修改失败", "旧密码错误" ) },
    };
public:
    ErrorInfoMgr();
    ~ErrorInfoMgr() = default;

    void displayer_error(QWidget* pWdgit, int32_t error );
};

#endif // ERRORINFOMGR_H
