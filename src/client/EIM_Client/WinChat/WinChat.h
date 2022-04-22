#ifndef WINCHAT_H
#define WINCHAT_H

#include <QWidget>

namespace Ui {
class WinChat;
}

class WinChat : public QWidget
{
    Q_OBJECT

public:
    explicit WinChat(QWidget *parent = nullptr);
    virtual ~WinChat() override;

    void init_windows();

private slots:

    void on_BtnLogout_clicked();

    void on_BtnAddFriend_clicked();

private:
    Ui::WinChat *ui;
};

#endif // WINCHAT_H
