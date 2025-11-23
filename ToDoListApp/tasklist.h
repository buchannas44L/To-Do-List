#ifndef TASKLIST_H
#define TASKLIST_H

#include <QObject>
#include <QList>
#include <QString>
#include <QUuid>
#include <QDateTime>

#include "Task.h"   // usa el wrapper, que a su vez incluye task.h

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
                 const QDateTime &dueDate = QDateTime());

    bool addTask(const Task &task);          // por si ya tienes un Task creado
    bool removeAt(int index);
    bool removeById(const QUuid &id);
    bool clear();

    // --- Actualizar propiedades por ID ---
    bool markCompletedById(const QUuid &id, bool completed = true);
    bool updateTitleById(const QUuid &id, const QString &title);
    bool updatePriorityById(const QUuid &id, int priority);
    bool updateDueDateById(const QUuid &id, const QDateTime &dueDate);

    // --- Persistencia en JSON ---
    void   setStoragePath(const QString &absolutePath); // opcional: ruta personalizada
    QString storagePath() const;
    bool   save() const;   // guarda en disco
    bool   load();         // carga de disco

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
};

#endif // TASKLIST_H
