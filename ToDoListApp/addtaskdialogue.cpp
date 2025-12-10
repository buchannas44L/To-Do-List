#include "addtaskdialogue.h"
#include "ui_addtaskdialogue.h"
#include <QFileDialog>
#include <QFileInfo>

addTaskDialogue::addTaskDialogue(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::addTaskDialogue)
{
    ui->setupUi(this);
    // Inicializamos el ID como nulo (significa que es una tarea NUEVA por defecto)
    m_taskId = QUuid();
}

addTaskDialogue::~addTaskDialogue()
{
    delete ui;
}

QString addTaskDialogue::getTaskName()
{
    // Usamos toPlainText porque tu UI usa un cuadro de texto grande
    return ui->titleInput->toPlainText();
}

QString addTaskDialogue::getPriority()
{
    return ui->comboBox->currentText();
}

QDateTime addTaskDialogue::getDate()
{
    return ui->dateTimeEdit->dateTime();
}

QString addTaskDialogue::getSelectedFilePath()
{
    return m_selectedPath;
}

// --- NUEVO: Getter para el ID ---
QUuid addTaskDialogue::getTaskId() const
{
    return m_taskId;
}

// --- NUEVO: Cargar datos para editar ---
void addTaskDialogue::loadTaskForEdit(const Task &task)
{
    // 1. Guardamos el ID para saber cuál tarea estamos actualizando
    m_taskId = task.id();

    // 2. Rellenamos el Título
    ui->titleInput->setPlainText(task.title());

    // 3. Rellenamos la Fecha
    ui->dateTimeEdit->setDateTime(task.dueDate());

    // 4. Seleccionamos la Prioridad correcta en el ComboBox
    QString priorityText;
    if (task.priority() == 3) priorityText = "High";
    else if (task.priority() == 2) priorityText = "Medium";
    else priorityText = "Low";

    // Buscamos el texto en el combo y lo seleccionamos
    int index = ui->comboBox->findText(priorityText);
    if (index != -1) {
        ui->comboBox->setCurrentIndex(index);
    }

    // 5. Si tiene archivo, lo mostramos y guardamos la ruta
    if (!task.filePath().isEmpty()) {
        m_selectedPath = task.filePath();
        QFileInfo fileInfo(m_selectedPath);
        ui->fileLabel->setText(fileInfo.fileName());
    }

    // Cambiamos el título de la ventana para que se vea pro
    this->setWindowTitle("Edit Task");
}

void addTaskDialogue::on_add_clicked()
{
    this->accept();
}

void addTaskDialogue::on_attachButton_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "Attach File",
                                                    "",
                                                    "All Files (*.*)");

    if (!fileName.isEmpty()) {
        m_selectedPath = fileName;
        QFileInfo fileInfo(fileName);
        ui->fileLabel->setText(fileInfo.fileName());
    }
}
