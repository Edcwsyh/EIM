#include "ErrorInfoMgr.h"

ErrorInfoMgr::ErrorInfoMgr()
{

}

void ErrorInfoMgr::displayer_error(QWidget *pWdgit, int32_t error)
{
    char buffer[BUFSIZ];

    if ( auto oTarget = m_oErrorMap.find(error); oTarget == m_oErrorMap.end() ) {
        snprintf(buffer, BUFSIZ, "未知的错误，错误码 : %d", error);
        QMessageBox::information(pWdgit, QMessageBox::tr("系统异常"),QMessageBox::tr(buffer), QMessageBox::Ok, QMessageBox::Ok);
    } else {
        auto& oErrorMap = oTarget->second;
        QMessageBox::information(pWdgit, QMessageBox::tr(oErrorMap.m_error_window),QMessageBox::tr(oErrorMap.m_error_info), QMessageBox::Ok, QMessageBox::Ok);
    }
}
