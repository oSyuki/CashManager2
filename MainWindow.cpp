#include "MainWindow.h"
#include "ui_mainwindow.h"
#include <QColor>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(
        ui->btnAddTransaction,
        &QPushButton::clicked,
        this,
        &MainWindow::handleAddTransaction
    );
}
void MainWindow::handleAddTransaction()
{
    std::string description = ui->txtDescription->text().toStdString();

    TransactionType type = (ui->cmbType->currentIndex() == 0)
        ? TransactionType::Income
        : TransactionType::Expense;

    double amount = ui->spnAmount->value();

    std::string date = ui->dateTransaction->date().toString("dd/MM/yyyy").toStdString();

    addTransaction(description, type, amount, date);

    ui->txtDescription->clear();
    ui->spnAmount->setValue(0.01);
    }

void MainWindow::addTransaction(
    const std::string& description,
    TransactionType type,
    double amount,
    const std::string& date
)
{
    ui->tableTransactions->insertRow(0);

    QString typeText = (type == TransactionType::Income) ? "Receita" : "Despesa";

    ui->tableTransactions->setItem(
    0, 1,
    new QTableWidgetItem(typeText)
);

    QColor typeColor = (type == TransactionType::Income)
    ? QColor("#34D399")
    : QColor("#FB7185");

    ui->tableTransactions->item(0, 1)->setForeground(typeColor);

    ui->tableTransactions->setItem(0, 0, new QTableWidgetItem(QString::fromStdString(description)));
    ui->tableTransactions->setItem(0, 2, new QTableWidgetItem(QString::number(amount, 'f', 2)));
    ui->tableTransactions->setItem(0, 3, new QTableWidgetItem(QString::fromStdString(date)));
}

MainWindow::~MainWindow()
{
    delete ui;
}