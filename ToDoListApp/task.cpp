#include "Task.h"

Task::Task(const QString &title, int priority, const QDateTime &dueDate)
    : m_title(title),
    m_completed(false),
    m_priority(priority),
    m_createdAt(QDateTime::currentDateTime()),
    m_dueDate(dueDate),
    m_id(QUuid::createUuid())
{
}

QString Task::title() const { return m_title; }
bool Task::isCompleted() const { return m_completed; }
int Task::priority() const { return m_priority; }
QDateTime Task::createdAt() const { return m_createdAt; }
QDateTime Task::dueDate() const { return m_dueDate; }
QUuid Task::id() const { return m_id; }

void Task::setTitle(const QString &title) { m_title = title; }
void Task::setCompleted(bool completed) { m_completed = completed; }
void Task::setPriority(int priority) { m_priority = priority; }
void Task::setDueDate(const QDateTime &dueDate) { m_dueDate = dueDate; }

void Task::write(QJsonObject &json) const {
    json["id"] = m_id.toString();
    json["title"] = m_title;
    json["completed"] = m_completed;
    json["priority"] = m_priority;
    json["createdAt"] = m_createdAt.toString(Qt::ISODate);
    json["dueDate"] = m_dueDate.isValid() ? m_dueDate.toString(Qt::ISODate) : "";
}

void Task::read(const QJsonObject &json) {
    m_id = QUuid(json["id"].toString());
    m_title = json["title"].toString();
    m_completed = json["completed"].toBool();
    m_priority = json["priority"].toInt();
    m_createdAt = QDateTime::fromString(json["createdAt"].toString(), Qt::ISODate);
    QString due = json["dueDate"].toString();
    if (!due.isEmpty())
        m_dueDate = QDateTime::fromString(due, Qt::ISODate);
}

bool Task::operator==(const Task &other) const {
    return m_id == other.m_id;
}

QDebug operator<<(QDebug dbg, const Task &task) {
    dbg.nospace() << "Task("
                  << "title=\"" << task.title() << "\", "
                  << "completed=" << task.isCompleted() << ", "
                  << "priority=" << task.priority() << ", "
                  << "id=" << task.id().toString() << ")";
    return dbg.space();
}
