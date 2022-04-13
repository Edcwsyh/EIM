#ifndef WINREGISTER_H
#define WINREGISTER_H

#include <QWidget>

namespace Ui {
class WinRegister;
}

class WinRegister : public QWidget
{
    Q_OBJECT

public:
    explicit WinRegister(QWidget *parent = nullptr);
    virtual ~WinRegister() override;

private:
    Ui::WinRegister *ui;
};

#endif // WINREGISTER_H
