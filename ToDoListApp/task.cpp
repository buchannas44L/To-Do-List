#include "task.h" // Asegúrate de que sea "task.h" (minúsculas o como esté tu archivo)
#include <QDebug>
#include <QUuid>

// --- Constructor Vacío ---
Task::Task()
    : m_completed(false),
    m_priority(1),
    m_filePath("") // Inicializamos vacío
{
}

// --- Constructor Principal ---
Task::Task(const QString &title, int priority, const QDateTime &dueDate, const QString &filePath)
    : m_title(title),
    m_completed(false),
    m_priority(priority),
    m_createdAt(QDateTime::currentDateTime()),
    m_dueDate(dueDate),
    m_id(QUuid::createUuid()),
    m_filePath(filePath) // Guardamos la ruta recibida
{
}

// --- Getters ---
QString Task::title() const { return m_title; }
bool Task::isCompleted() const { return m_completed; }
int Task::priority() const { return m_priority; }
QDateTime Task::createdAt() const { return m_createdAt; }
QDateTime Task::dueDate() const { return m_dueDate; }
QUuid Task::id() const { return m_id; }

// --- NUEVO Getter ---
QString Task::filePath() const { return m_filePath; }

// --- Setters ---
void Task::setTitle(const QString &title) { m_title = title; }
void Task::setCompleted(bool completed) { m_completed = completed; }
void Task::setPriority(int priority) { m_priority = priority; }
void Task::setDueDate(const QDateTime &dueDate) { m_dueDate = dueDate; }

// --- NUEVO Setter ---
void Task::setFilePath(const QString &filePath) { m_filePath = filePath; }

// --- Serialización JSON (Guardar) ---
void Task::write(QJsonObject &json) const {
    json["id"] = m_id.toString();
    json["title"] = m_title;
    json["completed"] = m_completed;
    json["priority"] = m_priority;
    json["createdAt"] = m_createdAt.toString(Qt::ISODate);
    json["dueDate"] = m_dueDate.isValid() ? m_dueDate.toString(Qt::ISODate) : "";

    // Guardamos el archivo
    json["filePath"] = m_filePath;
}

// --- Serialización JSON (Leer) ---
void Task::read(const QJsonObject &json) {
    m_id = QUuid(json["id"].toString());
    m_title = json["title"].toString();
    m_completed = json["completed"].toBool();
    m_priority = json["priority"].toInt();
    m_createdAt = QDateTime::fromString(json["createdAt"].toString(), Qt::ISODate);

    QString due = json["dueDate"].toString();
    if (!due.isEmpty())
        m_dueDate = QDateTime::fromString(due, Qt::ISODate);

    // Leemos el archivo si existe
    if (json.contains("filePath")) {
        m_filePath = json["filePath"].toString();
    }
}

// --- Operadores ---
bool Task::operator==(const Task &other) const {
    return m_id == other.m_id;
}

QDebug operator<<(QDebug dbg, const Task &task) {
    dbg.nospace() << "Task("
                  << "title=\"" << task.title() << "\", "
                  << "completed=" << task.isCompleted() << ", "
                  << "priority=" << task.priority() << ", "
                  << "file=" << task.filePath() << ", "
                  << "id=" << task.id().toString() << ")";
    return dbg.space();
}
