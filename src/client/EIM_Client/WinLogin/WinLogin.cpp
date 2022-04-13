#include "WinLogin.h"
#include "ui_WinLogin.h"

WinLogin::WinLogin(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::WinLogin)
{
    ui->setupUi(this);
}

WinLogin::~WinLogin()
{
    delete ui;
}

