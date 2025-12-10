#include "authmanager.h"
#include <QDebug>

AuthManager& AuthManager::GetInstance()
{
    static AuthManager instance;
    return instance;
}

AuthManager::AuthManager() : m_currentUser(""), m_isLogged(false) {}

QString AuthManager::getFilePath() const
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(path);
    if (!dir.exists()) dir.mkpath(".");
    return dir.filePath("users.json");
}

QJsonObject AuthManager::loadUsersData()
{
    QFile file(getFilePath());
    if (!file.open(QIODevice::ReadOnly)) return QJsonObject();
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    return doc.object();
}

bool AuthManager::saveUsersData(const QJsonObject& data)
{
    QFile file(getFilePath());
    if (!file.open(QIODevice::WriteOnly)) return false;
    QJsonDocument doc(data);
    file.write(doc.toJson());
    return true;
}

// --- REGISTRO ACTUALIZADO CON RESPUESTA DE SEGURIDAD ---
bool AuthManager::registerUsr(const QString& username, const QString& password, const QString& securityAnswer)
{
    QJsonObject data = loadUsersData();
    if (data.contains(username)) return false; // Usuario ya existe

    QJsonObject userData;
    userData["password"] = password;
    userData["answer"] = securityAnswer.trimmed().toLower(); // Guardamos en minúsculas para facilitar comparación

    data[username] = userData;
    return saveUsersData(data);
}

bool AuthManager::login(const QString& username, const QString& password)
{
    QJsonObject data = loadUsersData();
    if (data.contains(username)) {
        QJsonObject userData = data[username].toObject();
        if (userData["password"].toString() == password) {
            m_currentUser = username;
            m_isLogged = true;
            return true;
        }
    }
    return false;
}

void AuthManager::logOut()
{
    m_currentUser = "";
    m_isLogged = false;
}

bool AuthManager::isLogged() const { return m_isLogged; }
QString AuthManager::getCurrentUser() const { return m_currentUser; }

// --- NUEVAS FUNCIONES IMPLEMENTADAS ---

bool AuthManager::userExists(const QString& username)
{
    QJsonObject data = loadUsersData();
    return data.contains(username);
}

bool AuthManager::checkSecurityAnswer(const QString& username, const QString& answer)
{
    QJsonObject data = loadUsersData();
    if (!data.contains(username)) return false;

    QJsonObject userData = data[username].toObject();
    QString savedAnswer = userData["answer"].toString();

    // Comparamos ignorando mayúsculas/minúsculas
    return savedAnswer == answer.trimmed().toLower();
}

bool AuthManager::resetPassword(const QString& username, const QString& newPassword)
{
    QJsonObject data = loadUsersData();
    if (!data.contains(username)) return false;

    QJsonObject userData = data[username].toObject();

    // Mantenemos la respuesta vieja, solo cambiamos password
    userData["password"] = newPassword;

    data[username] = userData;
    return saveUsersData(data);
}
