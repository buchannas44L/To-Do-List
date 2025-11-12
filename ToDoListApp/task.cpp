#include "Task.h"
#include <QDebug>
#include <QUuid>

// --- ¡NUEVO BLOQUE DE CÓDIGO! ---
// Implementación del constructor vacío que necesita User::read()
Task::Task()
    : m_completed(false), // Por defecto, no está completada
    m_priority(1)       // Por defecto, prioridad 1
{
    // La función 'read(json)' se encargará de rellenar el ID, etc.
}

// --- Constructor (el que ya tenías) ---
Task::Task(const QString &title, int priority, const QDateTime &dueDate)
    : m_title(title),
    m_completed(false),
    m_priority(priority),
    m_createdAt(QDateTime::currentDateTime()), // Se asigna la fecha actual
    m_dueDate(dueDate),
    m_id(QUuid::createUuid()) // Se crea un ID único NUEVO
{
}

// --- Getters ---
QString Task::title() const { return m_title; }
bool Task::isCompleted() const { return m_completed; }
int Task::priority() const { return m_priority; }
QDateTime Task::createdAt() const { return m_createdAt; }
QDateTime Task::dueDate() const { return m_dueDate; }
QUuid Task::id() const { return m_id; }

// --- Setters ---
void Task::setTitle(const QString &title) { m_title = title; }
void Task::setCompleted(bool completed) { m_completed = completed; }
void Task::setPriority(int priority) { m_priority = priority; }
void Task::setDueDate(const QDateTime &dueDate) { m_dueDate = dueDate; }

// --- Serialización JSON (Guardar/Cargar) ---
void Task::write(QJsonObject &json) const {
    json["id"] = m_id.toString();
    json["title"] = m_title;
    json["completed"] = m_completed;
    json["priority"] = m_priority;
    json["createdAt"] = m_createdAt.toString(Qt::ISODate);
    json["dueDate"] = m_dueDate.isValid() ? m_dueDate.toString(Qt::ISODate) : "";
}

void Task::read(const QJsonObject &json) {
    // Rellena el objeto (creado con el constructor vacío)
    m_id = QUuid(json["id"].toString());
    m_title = json["title"].toString();
    m_completed = json["completed"].toBool();
    m_priority = json["priority"].toInt();
    m_createdAt = QDateTime::fromString(json["createdAt"].toString(), Qt::ISODate);

    QString due = json["dueDate"].toString();
    if (!due.isEmpty())
        m_dueDate = QDateTime::fromString(due, Qt::ISODate);
}

// --- Operadores ---
bool Task::operator==(const Task &other) const {
    // Compara dos tareas por su ID único
    return m_id == other.m_id;
}

// Operador para poder usar qDebug() << task;
QDebug operator<<(QDebug dbg, const Task &task) {
    dbg.nospace() << "Task("
                  << "title=\"" << task.title() << "\", "
                  << "completed=" << task.isCompleted() << ", "
                  << "priority=" << task.priority() << ", "
                  << "id=" << task.id().toString() << ")";
    return dbg.space();
}






