#include "authmanager.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStandardPaths>
#include <QDir>


AuthManager::AuthManager(): m_currentUser(nullptr)
{
    loadDB();
}

AuthManager::~AuthManager()
{
    saveDB();
}

AuthManager& AuthManager::GetInstance()
{

    static AuthManager instance;
    return instance;
}

QString AuthManager::getDBPath() const
{
    QString appDataPath = QStandardPaths::writableLocation(
        QStandardPaths::AppDataLocation
        );

    QDir dir;
    if (!dir.exists(appDataPath)) {
        dir.mkpath(appDataPath);
    }

    return appDataPath + "/database.json";
}
bool AuthManager::loadDB()
{
    QString filePath = getDBPath();
    QFile file(filePath);

    if (!file.exists()) {

        return true;
    }

    if (!file.open(QIODevice::ReadOnly)) {

        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);

    if (doc.isNull() || !doc.isObject()) {

        return false;
    }

    QJsonObject root = doc.object();

    QJsonArray usersArray = root["users"].toArray();

    m_users.clear();

    for (int i = 0; i < usersArray.size(); i++)
    {
        QJsonObject userObj = usersArray[i].toObject();

        User user;
        user.read(userObj);
        m_users.append(user);
    }

    return true;

}

bool AuthManager::saveDB()
{
    QString filePath = getDBPath();

    QFile file(filePath);

    QJsonArray usersArr;

    for (int i = 0; i < m_users.size(); i++)
    {
        QJsonObject userObj;
        m_users[i].write(userObj);
        usersArr.append(userObj);
    }

    QJsonObject root;
    root["users"] = usersArr;

    QJsonDocument doc(root);

    if (!file.open(QIODevice::WriteOnly)) {

        return false;
    }

    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    return true;
}

User* AuthManager::findUser(const QString &username)
{
    for (int i = 0; i < m_users.size(); i++ )
    {
        if (m_users[i].username() == username)
        {
            return &m_users[i];
        }
    }

    return nullptr;
}

bool AuthManager::registerUsr(const QString &username, const QString &password)
{
    if (findUser(username) != nullptr)
    {
        return false;
    }

    User newUser (username);
    newUser.setPassword(password);

    m_users.append(newUser);

    saveDB();

    return true;
}

bool AuthManager::login(const QString &username, const QString &password)
{
    User* registeredUser = findUser(username);

    if (registeredUser == nullptr)
    {
        return false;
    }

    if(registeredUser->checkPassword(password))
    {
        m_currentUser = registeredUser;

        return true;
    }

    return false;
}
void AuthManager::logOut()
{
    m_currentUser = nullptr;
}

bool AuthManager::isLoggedIN() const
{
    return m_currentUser != nullptr;
}

User* AuthManager::currntUser()
{
    return m_currentUser;
}
