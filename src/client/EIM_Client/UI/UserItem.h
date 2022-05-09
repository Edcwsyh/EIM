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
    uint64_t get_userid() const noexcept { return m_ullUserID;}
    const std::string& get_verify_info() const noexcept { return m_verifyInfo; }

    void set_account(const QString& account);
    void set_username(const QString& username);
    void set_userid(uint64_t ullUserID) { m_ullUserID = ullUserID; }
    void set_verify_info( const std::string& verifyInfo ) { m_verifyInfo = verifyInfo; }

    void set_data(uint64_t ullUserID, const QString& account, const QString& username){ set_userid(ullUserID),set_account(account); set_username(username);}

    void set_idx(uint32_t uIdx) { m_uIdx = uIdx; }
    uint32_t get_idx( ) const noexcept { return m_uIdx; }
    void set_birthday( uint64_t birthday ) {m_birthday = birthday;}
    uint64_t get_birthday( ) const noexcept { return m_birthday; }

    void set_gender( uint8_t  gender ) { m_gender = gender; }
    uint8_t get_gender() const noexcept { return m_gender; }

private:
    Ui::UserItem *ui;
    uint64_t m_ullUserID;
    uint32_t m_uIdx;
    uint8_t m_gender;
    std::string m_verifyInfo;
    uint64_t m_birthday;
};

#endif // USERITEM_H
