#include "WinRegister.h"
#include "ui_WinRegister.h"

WinRegister::WinRegister(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WinRegister)
{
    ui->setupUi(this);
}

WinRegister::~WinRegister()
{
    delete ui;
}
