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

    void clear_register_info();

private slots:
    void on_BtnLogin_clicked();

    void on_BtnRegister_clicked();

private:
    Ui::WinRegister *ui;
};

#endif // WINREGISTER_H
