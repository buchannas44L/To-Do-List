#ifndef SIGNINDIALOGUE_H
#define SIGNINDIALOGUE_H

#include <QDialog>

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


private:
    Ui::signInDialogue *ui;

private slots:
    void on_register2_linkActivated(const QString &link);
    void on_login1_linkActivated(const QString &link);
};

#endif // SIGNINDIALOGUE_H
