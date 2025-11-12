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
    // --- Constructor ---

    Task(); // <-- ¡ESTA ES LA LÍNEA QUE FALTABA!

    // Valores por defecto: prioridad 1, sin fecha de vencimiento
    explicit Task(const QString &title,
                  int priority = 1,
                  const QDateTime &dueDate = QDateTime());

    QString title() const;
    bool isCompleted() const;
    int priority() const;
    QDateTime createdAt() const;
    QDateTime dueDate() const;
    QUuid id() const;

    void setTitle(const QString &title);
    void setCompleted(bool completed);
    void setPriority(int priority);
    void setDueDate(const QDateTime &dueDate);

    void write(QJsonObject &json) const;
    void read(const QJsonObject &json);

    bool operator==(const Task &other) const;

    friend QDebug operator<<(QDebug dbg, const Task &task);

private:
    QString m_title;
    bool m_completed;
    int m_priority;
    QDateTime m_createdAt;
    QDateTime m_dueDate;
    QUuid m_id;
};

#endif // TASK_H
