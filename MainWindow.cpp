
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

    loadTransactions();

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
    Transaction transaction;

    transaction.setId(nextTransactionId++);
    transaction.setDescription(description);
    transaction.setAmount(amount);
    transaction.setType(type);
    transaction.setDate(date);

    transactions.push_back(transaction);

    storage.save(transactions);

    if (type == TransactionType::Income) {
        totalIncome += amount;
    } else {
        totalExpense += amount;
    }

    updateSummary();

    displayTransaction(description, type, amount, date);
}

void MainWindow::displayTransaction(
    const std::string& description,
    TransactionType type,
    double amount,
    const std::string& date
)
{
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

void MainWindow::loadTransactions()
{
    transactions = storage.load();

    for (const Transaction& transaction : transactions) {
        if (transaction.getId() >= nextTransactionId) {
            nextTransactionId = transaction.getId() + 1;
        }
    }

    totalIncome = 0.0;
    totalExpense = 0.0;

    for (const Transaction& transaction : transactions) {
        if (transaction.getType() == TransactionType::Income) {
            totalIncome += transaction.getAmount();
        } else {
            totalExpense += transaction.getAmount();
        }
    }
    for (const Transaction& transaction : transactions) {
        displayTransaction(
            transaction.getDescription(),
            transaction.getType(),
            transaction.getAmount(),
            transaction.getDate()
        );
    };

    updateSummary();
}



MainWindow::~MainWindow()
{
    delete ui;
}
