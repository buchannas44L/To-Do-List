#ifndef TASKLIST_H
#define TASKLIST_H

#include <QObject>
#include <QList>
#include <QString>
#include <QUuid>
#include <QDateTime>

#include "Task.h"   // Asegúrate de que Task.h exista y esté correcto

class TaskList : public QObject
{
    Q_OBJECT

public:
    explicit TaskList(QObject *parent = nullptr);

    // --- Acceso básico ---
    const QList<Task> &tasks() const;
    int  size() const;
    bool isEmpty() const;
    Task taskAt(int index) const;
    int  indexOfId(const QUuid &id) const;

    // --- Gestión de tareas ---
    Task addTask(const QString &title,
                 int priority = 1,
                 const QDateTime &dueDate = QDateTime(),
                 const QString &filePath = QString());

    bool addTask(const Task &task);
    bool removeAt(int index);
    bool removeById(const QUuid &id);
    bool clear();

    // --- Actualizar propiedades por ID ---
    bool markCompletedById(const QUuid &id, bool completed = true);
    bool updateTitleById(const QUuid &id, const QString &title);
    bool updatePriorityById(const QUuid &id, int priority);
    bool updateDueDateById(const QUuid &id, const QDateTime &dueDate);

    // Función Maestra para Editar Tarea Completa
    bool updateTaskById(const QUuid &id,
                        const QString &newTitle,
                        int newPriority,
                        const QDateTime &newDueDate,
                        const QString &newFilePath);

    // --- Persistencia en JSON (POR USUARIO) ---
    void   setStoragePath(const QString &absolutePath);
    QString storagePath() const;

    bool   save() const;   // Guarda en el archivo del usuario actual

    // CAMBIO IMPORTANTE: load recibe el usuario para saber qué archivo abrir
    bool   load(const QString &username);

signals:
    void changed();
    void taskAdded(const Task &task);
    void taskRemoved(const QUuid &id);
    void taskUpdated(const Task &task);
    void listCleared();
    void loaded(int count) const;
    void saved(int count) const;

private:
    QString defaultStoragePath() const;

    QList<Task> m_tasks;
    QString     m_storagePath;

    // NUEVO: Variable para saber quién está logueado
    QString     m_currentUsername;
};

#endif // TASKLIST_H
