#include "addtaskdialogue.h"
#include "ui_addtaskdialogue.h"

addTaskDialogue::addTaskDialogue(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::addTaskDialogue)
{
    ui->setupUi(this);
}

addTaskDialogue::~addTaskDialogue()
{
    delete ui;
}

QString addTaskDialogue::getTaskName()
{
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

void addTaskDialogue::on_add_clicked()
{
    this->accept();
}


