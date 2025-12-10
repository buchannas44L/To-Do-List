#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>
#include <QUuid>
#include <QDebug>

class Task
{
public:
    // Constructor vacío
    Task();

    // Constructor completo con argumentos
    explicit Task(const QString &title,
                  int priority = 1,
                  const QDateTime &dueDate = QDateTime(),
                  const QString &filePath = QString());

    // --- Getters (Para leer datos) ---
    QString title() const;
    bool isCompleted() const;
    int priority() const;
    QDateTime createdAt() const;
    QDateTime dueDate() const;
    QUuid id() const;
    QString filePath() const; // Para el archivo adjunto

    // --- Setters (Para modificar datos) ---
    void setTitle(const QString &title);
    void setCompleted(bool completed);
    void setPriority(int priority);
    void setDueDate(const QDateTime &dueDate);
    void setFilePath(const QString &filePath); // Para guardar la ruta del archivo

    // --- Funciones para Guardar/Cargar (JSON) ---
    void write(QJsonObject &json) const;
    void read(const QJsonObject &json);

    // Operadores necesarios para comparar y debuguear
    bool operator==(const Task &other) const;
    friend QDebug operator<<(QDebug dbg, const Task &task);

private:
    QString m_title;
    bool m_completed;
    int m_priority;
    QDateTime m_createdAt;
    QDateTime m_dueDate;
    QUuid m_id;
    QString m_filePath; // Variable que guarda la ruta del archivo
};

#endif // TASK_H
