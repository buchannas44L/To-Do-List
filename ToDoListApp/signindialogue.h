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

private:
    Ui::signInDialogue *ui;

private slots:
    void on_goto_registerLink_linkActivated(const QString &link);
    void on_goto_loginLink_linkActivated(const QString &link);
};

#endif // SIGNINDIALOGUE_H
