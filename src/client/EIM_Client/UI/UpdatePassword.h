#ifndef UPDATEPASSWORD_H
#define UPDATEPASSWORD_H

#include <QWidget>

namespace Ui {
class UpdatePassword;
}

class UpdatePassword : public QWidget
{
    Q_OBJECT

public:
    explicit UpdatePassword(QWidget *parent = nullptr);
    ~UpdatePassword() override;

    virtual void closeEvent(QCloseEvent*) override;

private slots:
    void on_BtnModify_clicked();

private:
    Ui::UpdatePassword *ui;
};

#endif // UPDATEPASSWORD_H
