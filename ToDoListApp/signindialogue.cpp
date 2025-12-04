#include "signindialogue.h"
#include "ui_signindialogue.h"
#include <QDebug>
#include <QMessageBox>
#include "addtaskdialogue.h"
#include "tasklist.h"
#include <QSettings>

signInDialogue::signInDialogue(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::signInDialogue)
    , m_auth(AuthManager::GetInstance())
{
    ui->setupUi(this);

    QSettings setting("Equipo2", "Fokus");

    bool remember = setting.value("remember", false).toBool();

    if (remember) {
        QString savedUser = setting.value("username").toString();
        QString savedPass = setting.value("password").toString();

        ui->username->setText(savedUser);
        ui->password->setText(savedPass);

        ui->checkBox->setChecked(true);
    }

    m_taskList.load();
    refreshTaskListUI();

}

signInDialogue::~signInDialogue()
{
    delete ui;
}

void signInDialogue::refreshTaskListUI(QString searchText)
{
    ui->listWidget->clear();
    ui->listWidget_2->clear();

    const QList<Task>& allTasks = m_taskList.tasks();


    for (const Task &t : allTasks) {

        if (!searchText.isEmpty() && !t.title().contains(searchText, Qt::CaseInsensitive))
        {
            continue;
        }

        QString priorityLabel;

        if (t.priority() == 3)
        {priorityLabel = "High";}
        else if (t.priority() == 2)
        {priorityLabel = "Med";}
        else {priorityLabel = "Low";}

        QString date = t.dueDate().toString("MMM d");

        QString text = t.title() + " \nDue: " + date + "    " + priorityLabel;

        QListWidgetItem *item = new QListWidgetItem(text);

        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);

        if (t.isCompleted()) {
            item->setCheckState(Qt::Checked);
        } else {
            item->setCheckState(Qt::Unchecked);
        }

        ui->listWidget->addItem(item);

        QListWidgetItem *itemDash = new QListWidgetItem(text);

        itemDash->setFlags(itemDash->flags() | Qt::ItemIsUserCheckable);
        if (t.isCompleted()) {
            itemDash->setCheckState(Qt::Checked);
        } else {
            itemDash->setCheckState(Qt::Unchecked);
        }

        ui->listWidget_2->addItem(itemDash);

    }
}

void signInDialogue::on_Addtask_clicked()
{
    addTaskDialogue taskWindow(this);


    if (taskWindow.exec() == QDialog::Accepted) {

        QString title = taskWindow.getTaskName();
        QString priorityText = taskWindow.getPriority();
        QDateTime dateTime = taskWindow.getDate();

        int priorityNumber;

        if(priorityText == "High") {
            priorityNumber = 3;
        }else if (priorityText == "Medium"){
            priorityNumber = 2;
        }else{
            priorityNumber = 1;
        }

        m_taskList.addTask(title, priorityNumber, dateTime);

        if(m_taskList.save()){
            qDebug() << "Task Added";
        }
        else{
            qDebug() << "Failed to Add";
        }

        refreshTaskListUI();
    }
}

void signInDialogue::on_register2_linkActivated(const QString &link)
{
    qDebug() << "link touch: " << link;
    navigateToPage(RegisterPG);

}

void signInDialogue::on_login1_linkActivated(const QString &link)
{
    navigateToPage(LoginPG);
}

void signInDialogue::navigateToPage(int pgIndex)
{
    ui->stackedWidget->setCurrentIndex(pgIndex);
    this->show();
}

void signInDialogue::showLoginPG()
{
    navigateToPage(LoginPG);
}

void signInDialogue::showRegisterPG()
{
    navigateToPage(RegisterPG);
}

void signInDialogue::on_pushButton_clicked()
{
    QString username = ui->username->text().trimmed();
    QString password = ui->password->text().trimmed();

    if (username.isEmpty() || password.isEmpty())
    {
        QMessageBox::warning(this, "Error", "Please fill all the spaces");
        return;
    }

    if (m_auth.login(username,password))
    {

        QSettings setting("Equipo2", "Fokus");

        if (ui->checkBox->isChecked())
        {
            setting.setValue("username", username);
            setting.setValue("password", password);
            setting.setValue("remember", true);
        }else{
            setting.clear();
        }

        ui->welcome->setText("Welcome " + username + "!");
        ui->welcome2->setText("Welcome " + username + "!");
        ui->welcome1->setText("Welcome " + username + "!");


        navigateToPage(DashBoardPG);
    }
    else
    {
        QMessageBox::warning(this, "Error", "Wrong user or password");

    }
}

void signInDialogue::on_pushButton_3_clicked()
{
    QString username = ui->username1->text().trimmed();
    QString password = ui->password1->text().trimmed();

    if (username.isEmpty() || password.isEmpty())
    {
        QMessageBox::warning(this, "Error", "Please fill all the spaces");
        return;
    }

    if(username.length() < 5)
    {
        QMessageBox::warning(this, "Error", "The username must be at least 5 characters long");
        return;
    }

    if(password.length() < 7)
    {
        QMessageBox::warning(this, "Error", "The password must be at least 7 characters long");
        return;
    }

    if (m_auth.registerUsr(username,password))
    {
        m_auth.login(username,password);

        QSettings setting("Equipo2", "Fokus");

        if (ui->checkBox->isChecked())
        {
            setting.setValue("username", username);
            setting.setValue("password", password);
            setting.setValue("remember", true);
        }else{
            setting.clear();
        }

        ui->welcome->setText("Welcome " + username + "!");
        ui->welcome2->setText("Welcome " + username + "!");
        ui->welcome1->setText("Welcome " + username + "!");

        ui->username1->clear();
        ui->password1->clear();

        navigateToPage(DashBoardPG);
    }
    else
    {
        QMessageBox::warning(this, "Error", "User already exists");
    }

}

void signInDialogue::on_task_clicked()
{
    navigateToPage(TaskPG);

}

void signInDialogue::on_task1_clicked()
{
    navigateToPage(TaskPG);

}

void signInDialogue::on_task2_clicked()
{
    navigateToPage(TaskPG);

}

void signInDialogue::on_dashboard_clicked()
{
    navigateToPage(DashBoardPG);
}

void signInDialogue::on_dashboard1_clicked()
{
    navigateToPage(DashBoardPG);
}

void signInDialogue::on_dashboard2_clicked()
{
    navigateToPage(DashBoardPG);
}

void signInDialogue::on_calendar_clicked()
{
    navigateToPage(CalendarPG);
}

void signInDialogue::on_calendar1_clicked()
{
    navigateToPage(CalendarPG);
}

void signInDialogue::on_calendar2_clicked()
{
    navigateToPage(CalendarPG);
}

void signInDialogue::on_taskButton2_clicked()
{
    navigateToPage(TaskPG);
}


void signInDialogue::on_taskButton2_2_clicked()
{
    navigateToPage(CalendarPG);
}


void signInDialogue::on_search_textChanged(const QString &arg1)
{
    refreshTaskListUI(arg1);
}

