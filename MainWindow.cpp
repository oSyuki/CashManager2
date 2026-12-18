
#include "MainWindow.h"
#include "ui_mainwindow.h"

#include <QColor>
#include <QPushButton>
#include <QLocale>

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
    TransactionDialog dialog(this);

    if (dialog.exec() == QDialog::Accepted) {
        addTransaction(
            dialog.getDescription(),
            dialog.getType(),
            dialog.getAmount(),
            dialog.getDate()
        );
    }
}

void MainWindow::addTransaction(
    const std::string& description,
    TransactionType type,
    double amount,
    const std::string& date
)
{
    if (type == TransactionType::Income) {
        totalIncome += amount;
    } else {
        totalExpense += amount;
    }

    updateSummary();

    ui->tableTransactions->insertRow(0);

    QString typeText = (type == TransactionType::Income)
        ? "Receita" : "Despesa";

    ui->tableTransactions->setItem(
        0, 1,
        new QTableWidgetItem(typeText)
    );

    QColor typeColor = (type == TransactionType::Income)
        ? QColor("#34D399")
        : QColor("#FB7185");

    ui->tableTransactions->item(0, 1)->setForeground(typeColor);

    ui->tableTransactions->setItem(
        0, 0,
        new QTableWidgetItem(QString::fromStdString(description))
    );

    ui->tableTransactions->setItem(
        0, 2,
        new QTableWidgetItem(QString::number(amount, 'f', 2))
    );

    ui->tableTransactions->setItem(
        0, 3,
        new QTableWidgetItem(QString::fromStdString(date))
    );
}

void MainWindow::updateSummary()
{
    const QLocale brazilianLocale(
        QLocale::Portuguese,
        QLocale::Brazil
    );

    const double balance = totalIncome - totalExpense;

    ui->lblIncomeValue->setText(
        brazilianLocale.toCurrencyString(totalIncome)
    );

    ui->lblExpenseValue->setText(
        brazilianLocale.toCurrencyString(totalExpense)
    );

    ui->lblBalanceValue->setText(
        brazilianLocale.toCurrencyString(balance)
    );
}

MainWindow::~MainWindow()
{
    delete ui;
}
