#include "signindialogue.h"
#include "ui_signindialogue.h"

signInDialogue::signInDialogue(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::signInDialogue)
{
    ui->setupUi(this);
}

signInDialogue::~signInDialogue()
{
    delete ui;
}

void signInDialogue::on_goto_registerLink_linkActivated(const QString &link)
{
    ui->stackedWidget->setCurrentIndex(1);
}

void signInDialogue::on_goto_loginLink_linkActivated(const QString &link)
{
    ui->stackedWidget->setCurrentIndex(0);
}
