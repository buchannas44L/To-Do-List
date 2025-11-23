#include "mainwindow.h"
#include "./ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    appDialogue = new signInDialogue(this);

    connect(ui->login, &QPushButton::clicked,
            this, &MainWindow::on_login_clicked);

    connect(ui->register1, &QPushButton::clicked,
            this, &MainWindow::on_register1_clicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_login_clicked()
{
    this->hide();
    appDialogue -> showLoginPG();
}

void MainWindow::on_register1_clicked()
{
    this->hide();
    appDialogue -> showRegisterPG();
}


void MainWindow::on_MainWindow_iconSizeChanged(const QSize &iconSize)
{

}

