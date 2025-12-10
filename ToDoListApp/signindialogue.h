#ifndef SIGNINDIALOGUE_H
#define SIGNINDIALOGUE_H

#include <QDialog>
#include <QMenu>
#include <QPoint>
#include <QListWidgetItem>
#include "authmanager.h"
#include "tasklist.h"
#include <QPalette>
#include "Task.h"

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

    // Función auxiliar
    void updateTaskStatus(QListWidgetItem *item);

    void refreshTaskListUI(QString searchText = "");
    void tryTaskAction(QListWidget* listWidget, const QPoint &pos);
    void highlightTaskDates();

private slots:
    void on_register2_linkActivated(const QString &link);
    void on_login1_linkActivated(const QString &link);

    void on_pushButton_clicked();   // Botón de LOGIN
    void on_pushButton_3_clicked(); // Botón de REGISTRO (Actualizado)

    // --- NUEVO: Slot para recuperar contraseña ---
    void on_forgotButton_clicked();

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

    void on_signOutButton_clicked();

    // Slots de listas
    void on_listWidget_itemChanged(QListWidgetItem *item);
    void on_listWidget_2_itemChanged(QListWidgetItem *item);
    void on_listWidget_3_itemChanged(QListWidgetItem *item);

    void on_listWidget_customContextMenuRequested(const QPoint &pos);
    void on_listWidget_2_customContextMenuRequested(const QPoint &pos);

    void on_sortComboBox_currentIndexChanged(int index);

    void on_bigCalendar_selectionChanged();
    void on_calendarWidget_selectionChanged();

    void on_listWidget_6_itemDoubleClicked(QListWidgetItem *item);
    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);
};

#endif
