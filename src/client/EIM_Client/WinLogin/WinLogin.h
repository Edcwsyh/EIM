#ifndef WINLOGIN_H
#define WINLOGIN_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class WinLogin; }
QT_END_NAMESPACE

class WinLogin : public QMainWindow
{
    Q_OBJECT

public:
    WinLogin(QWidget *parent = nullptr);
    virtual ~WinLogin() override;


private slots:
    void on_BtnRegister_clicked();

    void on_BtnLogin_clicked();

private:
    Ui::WinLogin *ui;
};
#endif // WINLOGIN_H
