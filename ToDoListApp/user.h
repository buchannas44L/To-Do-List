#ifndef USER_H
#define USER_H
#include <QString>
#include <QUuid>
#include "task.h"
#include <QList>

class User
{
private:
    QUuid m_id;
    QString m_username;
    QString m_hashedPassword;
    QList <Task> m_tasks;

public:

    User();
    explicit User(const QString &username);

    QUuid id() const;
    QString username() const;

    void setPassword(const QString &password);
    bool checkPassword(const QString &password) const;

    QList<Task>& tasks();
    const QList<Task>& tasks() const;

    void write(QJsonObject &json) const;
    void read(const QJsonObject &json);
};

#endif
