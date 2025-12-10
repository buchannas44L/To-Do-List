#include "signindialogue.h"
#include "ui_signindialogue.h"
#include <QDebug>
#include <QMessageBox>
#include <QMenu>
#include <algorithm>
#include "addtaskdialogue.h"
#include "tasklist.h"
#include <QSettings>
#include <QBrush>
#include <QTextCharFormat>
#include <QPalette>
#include <QDesktopServices>
#include <QUrl>
#include <QInputDialog> // Necesario para recuperación

signInDialogue::signInDialogue(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::signInDialogue)
    , m_auth(AuthManager::GetInstance())
{
    ui->setupUi(this);

    // --- MODO PASSWORD (Puntitos) ---
    ui->password->setEchoMode(QLineEdit::Password);
    ui->password1->setEchoMode(QLineEdit::Password);

    // ESTO OCULTA LA RESPUESTA DE SEGURIDAD:
    ui->securityAnswer->setEchoMode(QLineEdit::Password);
    // ------------------------------------

    // --- CONEXIONES ---
    connect(ui->bigCalendar, &QCalendarWidget::selectionChanged,
            this, &signInDialogue::on_bigCalendar_selectionChanged);

    connect(ui->calendarWidget, &QCalendarWidget::selectionChanged,
            this, &signInDialogue::on_calendarWidget_selectionChanged);

    connect(ui->listWidget_6, &QListWidget::itemDoubleClicked,
            this, &signInDialogue::on_listWidget_6_itemDoubleClicked);

    // Abrir archivos con doble clic
    connect(ui->listWidget, &QListWidget::itemDoubleClicked,
            this, &signInDialogue::on_listWidget_itemDoubleClicked);

    connect(ui->listWidget_2, &QListWidget::itemDoubleClicked,
            this, &signInDialogue::on_listWidget_itemDoubleClicked);

    connect(ui->listWidget_3, &QListWidget::itemDoubleClicked,
            this, &signInDialogue::on_listWidget_itemDoubleClicked);


    // --- COLORES ---
    QPalette palette;
    QColor mentaClaro(217, 237, 230);

    ui->stackedWidget->setAutoFillBackground(true);
    palette = ui->stackedWidget->palette();
    palette.setColor(QPalette::Window, mentaClaro);
    ui->stackedWidget->setPalette(palette);

    ui->calendarPage->setAutoFillBackground(true);
    palette = ui->calendarPage->palette();
    palette.setColor(QPalette::Window, mentaClaro);
    ui->calendarPage->setPalette(palette);

    ui->frame_12->setAutoFillBackground(true);
    palette = ui->frame_12->palette();
    palette.setColor(QPalette::Window, mentaClaro);
    ui->frame_12->setPalette(palette);

    ui->listWidget_6->setAutoFillBackground(true);
    palette = ui->listWidget_6->palette();
    palette.setColor(QPalette::Base, mentaClaro);
    ui->listWidget_6->setPalette(palette);

    ui->listWidget_4->setAutoFillBackground(true);
    palette = ui->listWidget_4->palette();
    palette.setColor(QPalette::Base, mentaClaro);
    ui->listWidget_4->setPalette(palette);

    QSettings setting("Equipo2", "Fokus");

    bool remember = setting.value("remember", false).toBool();

    if (remember) {
        QString savedUser = setting.value("username").toString();
        QString savedPass = setting.value("password").toString();

        ui->username->setText(savedUser);
        ui->password->setText(savedPass);

        ui->checkBox->setChecked(true);
    }

    // Nota: No cargamos tareas aquí porque aún no hay usuario logueado
    refreshTaskListUI();
}

signInDialogue::~signInDialogue()
{
    delete ui;
}

// --- LÓGICA DE UI ---

void signInDialogue::refreshTaskListUI(QString searchText)
{
    ui->listWidget->clear();    // Main
    ui->listWidget_2->clear();  // Dashboard Left
    ui->listWidget_3->clear();  // Dashboard Right

    QList<Task> sortedTasks = m_taskList.tasks();

    QString sortMode = ui->sortComboBox->currentText();
    if (sortMode == "Priority") {
        std::sort(sortedTasks.begin(), sortedTasks.end(), [](const Task &a, const Task &b) {
            return a.priority() > b.priority();
        });
    } else {
        std::sort(sortedTasks.begin(), sortedTasks.end(), [](const Task &a, const Task &b) {
            return a.dueDate() < b.dueDate();
        });
    }

    for (const Task &t : sortedTasks) {

        if (!searchText.isEmpty() && !t.title().contains(searchText, Qt::CaseInsensitive))
            continue;

        QString priorityLabel;
        if (t.priority() == 3) priorityLabel = "High";
        else if (t.priority() == 2) priorityLabel = "Med";
        else priorityLabel = "Low";

        QString date = t.dueDate().toString("MMM d");
        QString text = t.title() + " \nDue: " + date + "    " + priorityLabel;

        if (!t.filePath().isEmpty()) text += " [📎]";

        QListWidgetItem *itemMain = new QListWidgetItem(text);
        itemMain->setData(Qt::UserRole, t.id().toString());
        itemMain->setFlags(itemMain->flags() | Qt::ItemIsUserCheckable);

        if (t.isCompleted()) {
            itemMain->setCheckState(Qt::Checked);
            itemMain->setForeground(QBrush(Qt::gray));
        } else {
            itemMain->setCheckState(Qt::Unchecked);
            itemMain->setForeground(QBrush(Qt::black));
        }
        ui->listWidget->addItem(itemMain);

        QListWidgetItem *itemDash = itemMain->clone();
        itemDash->setFlags(itemDash->flags() | Qt::ItemIsUserCheckable);

        if (t.isCompleted()) {
            itemDash->setCheckState(Qt::Checked);
            itemDash->setForeground(QBrush(Qt::darkGray));
            ui->listWidget_3->addItem(itemDash);
        }
        else {
            itemDash->setCheckState(Qt::Unchecked);
            itemDash->setForeground(QBrush(Qt::black));
            ui->listWidget_2->addItem(itemDash);
        }
    }
}

void signInDialogue::highlightTaskDates()
{
    QTextCharFormat defaultFormat;
    ui->bigCalendar->setDateTextFormat(QDate(), defaultFormat);
    ui->calendarWidget->setDateTextFormat(QDate(), defaultFormat);

    QTextCharFormat pendingFormat;
    pendingFormat.setBackground(QBrush(QColor(217, 237, 230)));
    pendingFormat.setForeground(QBrush(Qt::black));

    QTextCharFormat completedFormat;
    completedFormat.setBackground(QBrush(QColor(204, 204, 204)));
    completedFormat.setForeground(QBrush(Qt::darkGray));

    QList<QDate> daysWithPendingTasks;
    QList<QDate> daysWithTasks;

    const QList<Task>& allTasks = m_taskList.tasks();

    for (const Task &t : allTasks) {
        if (!t.dueDate().isValid()) continue;
        QDate taskDate = t.dueDate().date();
        daysWithTasks.append(taskDate);
        if (!t.isCompleted()) daysWithPendingTasks.append(taskDate);
    }

    for (const QDate &date : daysWithTasks) {
        if (daysWithPendingTasks.contains(date)) {
            ui->bigCalendar->setDateTextFormat(date, pendingFormat);
            ui->calendarWidget->setDateTextFormat(date, pendingFormat);
        } else {
            ui->bigCalendar->setDateTextFormat(date, completedFormat);
            ui->calendarWidget->setDateTextFormat(date, completedFormat);
        }
    }
}

void signInDialogue::on_bigCalendar_selectionChanged()
{
    QDate selectedDate = ui->bigCalendar->selectedDate();
    ui->listWidget_6->clear();

    const QList<Task>& allTasks = m_taskList.tasks();

    for (const Task &t : allTasks) {
        if (t.dueDate().date() == selectedDate) {
            QString priorityLabel;
            if (t.priority() == 3) priorityLabel = "High";
            else if (t.priority() == 2) priorityLabel = "Med";
            else priorityLabel = "Low";

            QString date = t.dueDate().toString("HH:mm");
            QString text = t.title() + " \nTime: " + date + "    " + priorityLabel;

            if (!t.filePath().isEmpty()) text += " [📎]";

            QListWidgetItem *item = new QListWidgetItem(text);
            item->setData(Qt::UserRole, t.id().toString());

            if (t.isCompleted()) item->setForeground(QBrush(Qt::gray));

            ui->listWidget_6->addItem(item);
        }
    }
}

void signInDialogue::on_calendarWidget_selectionChanged()
{
    QDate selectedDate = ui->calendarWidget->selectedDate();
    ui->listWidget_4->clear();

    const QList<Task>& allTasks = m_taskList.tasks();

    for (const Task &t : allTasks) {
        if (t.dueDate().date() == selectedDate) {

            QString time = t.dueDate().toString("HH:mm");
            QString text = time + " " + t.title();

            QListWidgetItem *item = new QListWidgetItem(text);
            item->setData(Qt::UserRole, t.id().toString());

            if (t.isCompleted()) {
                item->setForeground(QBrush(Qt::gray));
                QFont font = item->font();
                font.setStrikeOut(true);
                item->setFont(font);
            }

            ui->listWidget_4->addItem(item);
        }
    }
}

void signInDialogue::on_listWidget_6_itemDoubleClicked(QListWidgetItem *item) { navigateToPage(TaskPG); }

void signInDialogue::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QString idString = item->data(Qt::UserRole).toString();
    if (idString.isEmpty()) return;

    QUuid id(idString);
    const QList<Task>& allTasks = m_taskList.tasks();

    for (const Task &t : allTasks) {
        if (t.id() == id) {
            QString path = t.filePath();
            if (!path.isEmpty()) {
                QMessageBox::StandardButton reply;
                reply = QMessageBox::question(this, "Attachment",
                                              "This task has an attached file:\n" + path + "\n\nDo you want to open it?",
                                              QMessageBox::Yes|QMessageBox::No);
                if (reply == QMessageBox::Yes) {
                    QDesktopServices::openUrl(QUrl::fromLocalFile(path));
                }
            }
            break;
        }
    }
}

void signInDialogue::updateTaskStatus(QListWidgetItem *item)
{
    static bool isUpdating = false;
    if (isUpdating) return;

    QString idString = item->data(Qt::UserRole).toString();
    if (idString.isEmpty()) return;
    QUuid id(idString);

    bool completed = (item->checkState() == Qt::Checked);

    m_taskList.markCompletedById(id, completed);
    m_taskList.save();

    isUpdating = true;
    highlightTaskDates();
    refreshTaskListUI();
    on_calendarWidget_selectionChanged();
    isUpdating = false;
}

// SLOTS DE INTERACCIÓN
void signInDialogue::on_listWidget_itemChanged(QListWidgetItem *item) { updateTaskStatus(item); }
void signInDialogue::on_listWidget_2_itemChanged(QListWidgetItem *item) { updateTaskStatus(item); }
void signInDialogue::on_listWidget_3_itemChanged(QListWidgetItem *item) { updateTaskStatus(item); }

void signInDialogue::tryTaskAction(QListWidget* listWidget, const QPoint &pos)
{
    QListWidgetItem *item = listWidget->itemAt(pos);
    if (!item) return;

    QString idString = item->data(Qt::UserRole).toString();
    if (idString.isEmpty()) return;
    QUuid id(idString);

    Task originalTask;
    bool found = false;
    for (const Task &t : m_taskList.tasks()) {
        if (t.id() == id) {
            originalTask = t;
            found = true;
            break;
        }
    }

    QMenu menu(this);
    QAction *editAction = menu.addAction("Edit Task");
    QAction *deleteAction = menu.addAction("Delete Task");
    QAction *chosen = menu.exec(listWidget->mapToGlobal(pos));

    if (chosen == deleteAction) {
        m_taskList.removeById(id);
        m_taskList.save();
        highlightTaskDates();
        refreshTaskListUI(ui->search->text());
        on_calendarWidget_selectionChanged();

    } else if (chosen == editAction && found) {
        addTaskDialogue taskWindow(this);
        taskWindow.loadTaskForEdit(originalTask);

        if (taskWindow.exec() == QDialog::Accepted) {
            QString title = taskWindow.getTaskName();
            QString priorityText = taskWindow.getPriority();
            QDateTime dateTime = taskWindow.getDate();
            QString filePath = taskWindow.getSelectedFilePath();

            int priorityNumber;
            if(priorityText == "High") priorityNumber = 3;
            else if (priorityText == "Medium") priorityNumber = 2;
            else priorityNumber = 1;

            m_taskList.updateTaskById(id, title, priorityNumber, dateTime, filePath);
            m_taskList.save();
            highlightTaskDates();
            refreshTaskListUI(ui->search->text());
            on_calendarWidget_selectionChanged();
        }
    }
}

void signInDialogue::on_listWidget_customContextMenuRequested(const QPoint &pos) { tryTaskAction(ui->listWidget, pos); }
void signInDialogue::on_listWidget_2_customContextMenuRequested(const QPoint &pos) { tryTaskAction(ui->listWidget_2, pos); }
void signInDialogue::on_sortComboBox_currentIndexChanged(int index) { refreshTaskListUI(ui->search->text()); }

void signInDialogue::on_Addtask_clicked()
{
    addTaskDialogue taskWindow(this);

    if (taskWindow.exec() == QDialog::Accepted) {
        QString title = taskWindow.getTaskName();
        QString priorityText = taskWindow.getPriority();
        QDateTime dateTime = taskWindow.getDate();
        QString filePath = taskWindow.getSelectedFilePath();

        int priorityNumber;
        if(priorityText == "High") priorityNumber = 3;
        else if (priorityText == "Medium") priorityNumber = 2;
        else priorityNumber = 1;

        m_taskList.addTask(title, priorityNumber, dateTime, filePath);

        m_taskList.save();
        highlightTaskDates();
        refreshTaskListUI();
        on_calendarWidget_selectionChanged();
    }
}

void signInDialogue::on_register2_linkActivated(const QString &link) { navigateToPage(RegisterPG); }
void signInDialogue::on_login1_linkActivated(const QString &link) { navigateToPage(LoginPG); }
void signInDialogue::navigateToPage(int pgIndex) { ui->stackedWidget->setCurrentIndex(pgIndex); this->show(); }
void signInDialogue::showLoginPG() { navigateToPage(LoginPG); }
void signInDialogue::showRegisterPG() { navigateToPage(RegisterPG); }

void signInDialogue::on_pushButton_clicked()
{
    QString username = ui->username->text().trimmed();
    QString password = ui->password->text().trimmed();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please fill all the spaces");
        return;
    }

    if (m_auth.login(username,password)) {
        QSettings setting("Equipo2", "Fokus");
        if (ui->checkBox->isChecked()) {
            setting.setValue("username", username);
            setting.setValue("password", password);
            setting.setValue("remember", true);
        }else{
            setting.clear();
        }
        ui->welcome->setText("Welcome " + username + "!");
        ui->welcome2->setText("Welcome " + username + "!");
        ui->welcome1->setText("Welcome " + username + "!");

        // --- CARGAR TAREAS DEL USUARIO ---
        m_taskList.load(username);
        refreshTaskListUI();
        highlightTaskDates();
        on_calendarWidget_selectionChanged();

        navigateToPage(DashBoardPG);
    } else {
        QMessageBox::warning(this, "Error", "Wrong user or password");
    }
}

// --- REGISTRO CORREGIDO ---
void signInDialogue::on_pushButton_3_clicked()
{
    QString username = ui->username1->text().trimmed();
    QString password = ui->password1->text().trimmed();

    // Leemos la caja securityAnswer
    QString answer = ui->securityAnswer->text().trimmed();

    if (username.isEmpty() || password.isEmpty() || answer.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please fill all the spaces, including security answer");
        return;
    }
    if(username.length() < 5) {
        QMessageBox::warning(this, "Error", "Username must be > 5 chars");
        return;
    }
    if(password.length() < 7) {
        QMessageBox::warning(this, "Error", "Password must be > 7 chars");
        return;
    }

    if (m_auth.registerUsr(username, password, answer)) {
        m_auth.login(username, password);
        QSettings setting("Equipo2", "Fokus");
        if (ui->checkBox->isChecked()) {
            setting.setValue("username", username);
            setting.setValue("password", password);
            setting.setValue("remember", true);
        } else {
            setting.clear();
        }
        ui->welcome->setText("Welcome " + username + "!");
        ui->welcome2->setText("Welcome " + username + "!");
        ui->welcome1->setText("Welcome " + username + "!");

        ui->username1->clear();
        ui->password1->clear();
        ui->securityAnswer->clear();

        // Cargar lista nueva para este usuario
        m_taskList.load(username);
        refreshTaskListUI();
        highlightTaskDates();
        on_calendarWidget_selectionChanged();

        navigateToPage(DashBoardPG);
    } else {
        QMessageBox::warning(this, "Error", "User already exists");
    }
}

void signInDialogue::on_forgotButton_clicked()
{
    bool ok;
    QString username = QInputDialog::getText(this, "Recovery",
                                             "Enter your username:",
                                             QLineEdit::Normal, "", &ok);
    if (!ok || username.isEmpty()) return;

    if (!m_auth.userExists(username)) {
        QMessageBox::warning(this, "Error", "User not found.");
        return;
    }

    QString answer = QInputDialog::getText(this, "Recovery",
                                           "Security Question:\nWhat is the name of your first pet?",
                                           QLineEdit::Normal, "", &ok);
    if (!ok || answer.isEmpty()) return;

    if (m_auth.checkSecurityAnswer(username, answer)) {

        QString newPass = QInputDialog::getText(this, "Reset Password",
                                                "Enter new password:",
                                                QLineEdit::Password, "", &ok);
        if (ok && !newPass.isEmpty()) {
            if (newPass.length() < 7) {
                QMessageBox::warning(this, "Error", "Password must be at least 7 chars.");
                return;
            }

            m_auth.resetPassword(username, newPass);
            QMessageBox::information(this, "Success", "Password changed! You can login now.");
        }
    } else {
        QMessageBox::warning(this, "Error", "Incorrect answer.");
    }
}

void signInDialogue::on_signOutButton_clicked()
{
    // --- (OPCIONAL) DESCOMENTAR SI NECESITAS BORRAR USUARIOS VIEJOS ---
    // QFile::remove(AuthManager::GetInstance().getFilePath());
    // ------------------------------------------------------------------

    m_auth.logOut();
    ui->username->clear();
    ui->password->clear();

    // Limpieza total
    ui->listWidget->clear();
    ui->listWidget_2->clear();
    ui->listWidget_3->clear();
    ui->listWidget_4->clear();
    ui->listWidget_6->clear();

    m_taskList.clear();

    navigateToPage(LoginPG);
}

void signInDialogue::on_task_clicked() { navigateToPage(TaskPG); }
void signInDialogue::on_task1_clicked() { navigateToPage(TaskPG); }
void signInDialogue::on_task2_clicked() { navigateToPage(TaskPG); }
void signInDialogue::on_dashboard_clicked() { navigateToPage(DashBoardPG); }
void signInDialogue::on_dashboard1_clicked() { navigateToPage(DashBoardPG); }
void signInDialogue::on_dashboard2_clicked() { navigateToPage(DashBoardPG); }
void signInDialogue::on_calendar_clicked() { navigateToPage(CalendarPG); }
void signInDialogue::on_calendar1_clicked() { navigateToPage(CalendarPG); }
void signInDialogue::on_calendar2_clicked() { navigateToPage(CalendarPG); }
void signInDialogue::on_taskButton2_clicked() { navigateToPage(TaskPG); }
void signInDialogue::on_taskButton2_2_clicked() { navigateToPage(CalendarPG); }
void signInDialogue::on_search_textChanged(const QString &arg1) { refreshTaskListUI(arg1); }
