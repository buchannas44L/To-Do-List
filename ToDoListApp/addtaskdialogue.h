#ifndef ADDTASKDIALOGUE_H
#define ADDTASKDIALOGUE_H

#include <QDialog>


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


public slots:


private slots:


    void on_add_clicked();

private:
    Ui::addTaskDialogue *ui;
};

#endif // ADDTASKDIALOGUE_H
