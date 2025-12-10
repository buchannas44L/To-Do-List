#include "tasklist.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>
#include <QSaveFile>
#include <QFile>
#include <QFileInfo>
#include <QDir>

TaskList::TaskList(QObject *parent)
    : QObject(parent)
{
}

// --- Acceso básico ---

const QList<Task> &TaskList::tasks() const
{
    return m_tasks;
}

int TaskList::size() const
{
    return m_tasks.size();
}

bool TaskList::isEmpty() const
{
    return m_tasks.isEmpty();
}

Task TaskList::taskAt(int index) const
{
    if (index < 0 || index >= m_tasks.size())
        return Task();     // Task vacío
    return m_tasks.at(index);
}

int TaskList::indexOfId(const QUuid &id) const
{
    for (int i = 0; i < m_tasks.size(); ++i) {
        if (m_tasks[i].id() == id)
            return i;
    }
    return -1;
}

// --- Gestión de tareas ---

Task TaskList::addTask(const QString &title, int priority, const QDateTime &dueDate, const QString &filePath)
{
    Task t(title, priority, dueDate, filePath);
    m_tasks.append(t);

    emit taskAdded(t);
    emit changed();

    return t;
}

bool TaskList::addTask(const Task &task)
{
    Task t = task;

    if (t.id().isNull()) {
        t = Task(task.title(), task.priority(), task.dueDate(), task.filePath());
        t.setCompleted(task.isCompleted());
    }

    if (indexOfId(t.id()) >= 0)
        return false;

    m_tasks.append(t);
    emit taskAdded(t);
    emit changed();
    return true;
}

bool TaskList::removeAt(int index)
{
    if (index < 0 || index >= m_tasks.size())
        return false;

    QUuid id = m_tasks.at(index).id();
    m_tasks.removeAt(index);

    emit taskRemoved(id);
    emit changed();
    return true;
}

bool TaskList::removeById(const QUuid &id)
{
    int idx = indexOfId(id);
    if (idx < 0)
        return false;

    m_tasks.removeAt(idx);
    emit taskRemoved(id);
    emit changed();
    return true;
}

bool TaskList::clear()
{
    if (m_tasks.isEmpty())
        return false;

    m_tasks.clear();
    emit listCleared();
    emit changed();
    return true;
}

// --- Actualizar propiedades por ID ---

bool TaskList::markCompletedById(const QUuid &id, bool completed)
{
    int idx = indexOfId(id);
    if (idx < 0)
        return false;

    m_tasks[idx].setCompleted(completed);
    emit taskUpdated(m_tasks[idx]);
    emit changed();
    return true;
}

bool TaskList::updateTitleById(const QUuid &id, const QString &title)
{
    int idx = indexOfId(id);
    if (idx < 0)
        return false;

    m_tasks[idx].setTitle(title);
    emit taskUpdated(m_tasks[idx]);
    emit changed();
    return true;
}

bool TaskList::updatePriorityById(const QUuid &id, int priority)
{
    int idx = indexOfId(id);
    if (idx < 0)
        return false;

    m_tasks[idx].setPriority(priority);
    emit taskUpdated(m_tasks[idx]);
    emit changed();
    return true;
}

bool TaskList::updateDueDateById(const QUuid &id, const QDateTime &dueDate)
{
    int idx = indexOfId(id);
    if (idx < 0)
        return false;

    m_tasks[idx].setDueDate(dueDate);
    emit taskUpdated(m_tasks[idx]);
    emit changed();
    return true;
}

// Función Maestra para Editar Tarea Completa
bool TaskList::updateTaskById(const QUuid &id, const QString &newTitle, int newPriority,
                              const QDateTime &newDueDate, const QString &newFilePath)
{
    int idx = indexOfId(id);
    if (idx < 0)
        return false;

    m_tasks[idx].setTitle(newTitle);
    m_tasks[idx].setPriority(newPriority);
    m_tasks[idx].setDueDate(newDueDate);
    m_tasks[idx].setFilePath(newFilePath);

    emit taskUpdated(m_tasks[idx]);
    emit changed();
    return true;
}

// --- Persistencia ---

void TaskList::setStoragePath(const QString &absolutePath)
{
    m_storagePath = absolutePath;
}

QString TaskList::storagePath() const
{
    if (!m_storagePath.isEmpty())
        return m_storagePath;

    return defaultStoragePath();
}

QString TaskList::defaultStoragePath() const
{
    const QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(base);
    if (!dir.exists()) dir.mkpath(".");

    // CAMBIO CLAVE: El nombre del archivo depende del usuario
    QString filename = "tasks.json"; // Default por si acaso
    if (!m_currentUsername.isEmpty()) {
        // Ejemplo: tasks_miguel.json
        filename = "tasks_" + m_currentUsername + ".json";
    }

    return dir.filePath(filename);
}

bool TaskList::save() const
{
    // Usa storagePath(), que ahora calcula el nombre correcto según el usuario
    QJsonArray array;
    for (const Task &t : m_tasks) {
        QJsonObject obj;
        t.write(obj);
        array.append(obj);
    }

    QSaveFile file(storagePath());
    if (!file.open(QIODevice::WriteOnly))
        return false;

    QJsonDocument doc(array);
    file.write(doc.toJson(QJsonDocument::Indented));

    if (!file.commit())
        return false;

    emit saved(m_tasks.size());
    return true;
}

// CAMBIO IMPORTANTE: Recibimos el usuario
bool TaskList::load(const QString &username)
{
    // 1. Guardamos el usuario actual
    m_currentUsername = username;

    // 2. Limpiamos la lista para no mezclar tareas del usuario anterior
    m_tasks.clear();

    // 3. Cargamos el archivo correspondiente (gracias a storagePath actualizado)
    QFile f(storagePath());

    if (!f.exists()) {
        // Archivo no existe (usuario nuevo), iniciamos lista vacía
        emit loaded(0);
        emit changed();
        return true;
    }

    if (!f.open(QIODevice::ReadOnly))
        return false;

    QJsonParseError err{};
    QJsonDocument doc = QJsonDocument::fromJson(f.readAll(), &err);
    if (err.error != QJsonParseError::NoError)
        return false;

    QList<Task> newList;

    if (doc.isArray()) {
        QJsonArray arr = doc.array();
        for (const QJsonValue &v : arr) {
            if (!v.isObject()) continue;
            QJsonObject obj = v.toObject();
            Task t;
            t.read(obj);
            newList.append(t);
        }
    } else if (doc.isObject()) {
        QJsonArray arr = doc.object().value("tasks").toArray();
        for (const QJsonValue &v : arr) {
            if (!v.isObject()) continue;
            QJsonObject obj = v.toObject();
            Task t;
            t.read(obj);
            newList.append(t);
        }
    }

    m_tasks = std::move(newList);
    emit loaded(m_tasks.size());
    emit changed();
    return true;
}
