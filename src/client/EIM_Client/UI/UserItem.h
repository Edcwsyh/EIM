#ifndef USERITEM_H
#define USERITEM_H

#include <QWidget>

namespace Ui {
class UserItem;
}

class UserItem : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QString account READ get_account WRITE set_account DESIGNABLE true)
    Q_PROPERTY(QString username READ get_username WRITE set_username DESIGNABLE true)

public:
    explicit UserItem(QWidget *parent = nullptr);
    virtual ~UserItem() override;

    QString get_account() const noexcept;
    QString get_username() const noexcept;

    void set_account(const QString& account);
    void set_username(const QString& username);

    void set_data(const QString& account, const QString& username){ set_account(account); set_username(username);}

private:
    Ui::UserItem *ui;
};

#endif // USERITEM_H
