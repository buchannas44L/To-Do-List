#ifndef ADDTASKDIALOGUE_H
#define ADDTASKDIALOGUE_H

#include <QDialog>
#include <QString>
#include <QDateTime>
#include <QUuid>      // Necesario para manejar IDs
#include "Task.h"     // Necesario para recibir la tarea a editar

namespace Ui {
class addTaskDialogue;
}

class addTaskDialogue : public QDialog
{
    Q_OBJECT

public:
    explicit addTaskDialogue(QWidget *parent = nullptr);
    ~addTaskDialogue();

    QString getTaskName();
    QString getPriority();
    QDateTime getDate();
    QString getSelectedFilePath();

    // --- NUEVO: Función para saber si estamos editando (devuelve el ID) ---
    QUuid getTaskId() const;

    // --- NUEVO: Función para rellenar la ventana con datos existentes ---
    void loadTaskForEdit(const Task &task);

private slots:
    void on_add_clicked();      // Tu botón "Add Task"
    void on_attachButton_clicked(); // Tu botón "Attach File"

private:
    Ui::addTaskDialogue *ui;

    QString m_selectedPath;

    // --- NUEVA VARIABLE: Guarda el ID si estamos editando ---
    QUuid m_taskId;
};

#endif // ADDTASKDIALOGUE_H
