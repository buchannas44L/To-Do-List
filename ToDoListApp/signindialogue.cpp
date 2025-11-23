#include "signindialogue.h"
#include "ui_signindialogue.h"
#include <QDebug>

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
