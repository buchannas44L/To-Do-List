#ifndef AUTHMANAGER_H
#define AUTHMANAGER_H

#include <QString>
#include <QObject>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QFile>
#include <QDir>
#include <QStandardPaths>

class AuthManager
{
public:
    static AuthManager& GetInstance();

    // Actualizamos para recibir la respuesta de seguridad
    bool registerUsr(const QString& username, const QString& password, const QString& securityAnswer);

    bool login(const QString& username, const QString& password);
    void logOut();
    bool isLogged() const;
    QString getCurrentUser() const;

    // --- NUEVAS FUNCIONES DE RECUPERACIÓN ---
    bool userExists(const QString& username);
    bool checkSecurityAnswer(const QString& username, const QString& answer);
    bool resetPassword(const QString& username, const QString& newPassword);

private:
    AuthManager();
    AuthManager(const AuthManager&) = delete;
    AuthManager& operator=(const AuthManager&) = delete;

    QString m_currentUser;
    bool m_isLogged;

    // Persistencia JSON
    QString getFilePath() const;
    QJsonObject loadUsersData();
    bool saveUsersData(const QJsonObject& data);
};

#endif // AUTHMANAGER_H
