#ifndef SIGNINDIALOGUE_H
#define SIGNINDIALOGUE_H

#include <QDialog>
#include "authmanager.h"
#include "tasklist.h"

namespace Ui {
class signInDialogue;
}

class signInDialogue : public QDialog
{
    Q_OBJECT

public:
    explicit signInDialogue(QWidget *parent = nullptr);
    ~signInDialogue();

    enum Pages {
        LoginPG = 0,
        RegisterPG = 4,
        DashBoardPG = 1,
        CalendarPG = 3,
        TaskPG = 2
    };

public slots:
    void navigateToPage(int pgIndex);
    void showLoginPG();
    void showRegisterPG();
    void on_Addtask_clicked();


private:
    Ui::signInDialogue *ui;
    AuthManager& m_auth;

    TaskList m_taskList;
    void refreshTaskListUI(QString searchText = "");

private slots:
    void on_register2_linkActivated(const QString &link);
    void on_login1_linkActivated(const QString &link);

    void on_pushButton_clicked();
    void on_pushButton_3_clicked();

    void on_task_clicked();
    void on_task1_clicked();
    void on_task2_clicked();

    void on_dashboard_clicked();
    void on_dashboard1_clicked();
    void on_dashboard2_clicked();

    void on_calendar_clicked();
    void on_calendar1_clicked();
    void on_calendar2_clicked();
    void on_taskButton2_clicked();
    void on_taskButton2_2_clicked();
    void on_search_textChanged(const QString &arg1);
};

#endif // SIGNINDIALOGUE_H
