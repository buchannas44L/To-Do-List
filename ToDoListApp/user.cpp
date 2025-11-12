#include "user.h"
#include <QCryptographicHash>
#include <QJsonArray>
#include <QJsonObject>

User::User() : m_id(){}

User::User(const QString &username) : m_username(username)
{
    m_id = QUuid::createUuid();
}

QUuid User::id() const {return m_id;}

QString User::username() const {return m_username; }

void User::setPassword(const QString &password)
{
    QByteArray passwordByte = password.toUtf8();
    QByteArray hash = QCryptographicHash::hash (passwordByte, QCryptographicHash::Sha256);
    m_hashedPassword = QString(hash.toHex());

}

bool User::checkPassword(const QString &password)const
{
    QByteArray passwordBytes = password.toUtf8();
    QByteArray hash = QCryptographicHash::hash(passwordBytes, QCryptographicHash::Sha256);
    QString hashedInput = QString(hash.toHex());
    return hashedInput == m_hashedPassword;
}

QList <Task> &User::tasks()
{
    return m_tasks;
}

const QList<Task>& User::tasks() const
{
    return m_tasks;
}

void User::write(QJsonObject &json) const
{
    json["id"] = m_id.toString();
    json["username"] = m_username;
    json["password"] = m_hashedPassword;

    QJsonArray tasksArray;
    for (const Task &task : m_tasks) {
        QJsonObject taskObject;
        task.write(taskObject);
        tasksArray.append(taskObject);
    }
    json["tasks"] = tasksArray;

}

void User::read(const QJsonObject &json)
{
    m_id = QUuid::fromString(json["id"].toString());
    m_username = json["username"].toString();
    m_hashedPassword = json["password"].toString();

    m_tasks.clear();
    QJsonArray tasksArray = json["tasks"].toArray();

    for (int i = 0; i < tasksArray.size(); ++i) {
        QJsonObject taskObject = tasksArray[i].toObject();
        Task task;
        task.read(taskObject);
        m_tasks.append(task);
    }
}
