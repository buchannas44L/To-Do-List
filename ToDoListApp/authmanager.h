#ifndef AUTHMANAGER_H
#define AUTHMANAGER_H

#include <QString>
#include <QList>
#include "user.h"

class AuthManager
{

private:

    AuthManager();
    ~AuthManager();

    AuthManager(const AuthManager&) = delete;
    AuthManager& operator = (const AuthManager&) = delete;

    User* m_currentUser;
    QList<User> m_users;

    QString getDBPath() const; //json
    bool loadDB();
    bool saveDB();
    User* findUser(const QString &username);


public:

    static AuthManager& GetInstance();

    bool registerUsr (const QString &username, const QString &password);
    bool login(const QString &username, const QString &password);
    void logOut();

    bool isLoggedIN() const;
    User* currntUser();
};

#endif
