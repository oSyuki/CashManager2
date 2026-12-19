
#include "MainWindow.h"
#include "ui_mainwindow.h"
#include "GradientBackground.h"

#include <algorithm>

#include <QGraphicsDropShadowEffect>
#include <QColor>
#include <QPushButton>
#include <QLocale>
#include <QHeaderView>
#include <QMessageBox>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    auto addGlow = [](QFrame *frame, const QColor &color) {
        auto *glow = new QGraphicsDropShadowEffect(frame);

        glow->setBlurRadius(28);
        glow->setOffset(0, 0);
        glow->setColor(color);

        frame->setGraphicsEffect(glow);
    };

    addGlow(ui->frameBalance, QColor("#8060A5FA"));
    addGlow(ui->frameIncome, QColor("#8034D399"));
    addGlow(ui->frameExpense, QColor("#80FB7185"));

    gradientBackground = new GradientBackground(ui->centralWidget);
    gradientBackground->lower();

    ui->tableTransactions->verticalHeader()->setVisible(false);
    ui->tableTransactions->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableTransactions->setSelectionBehavior(
    QAbstractItemView::SelectRows
);

    ui->tableTransactions->setSelectionMode(
        QAbstractItemView::SingleSelection
    );

    loadTransactions();

    connect(
        ui->btnAddTransaction,
        &QPushButton::clicked,
        this,
        &MainWindow::handleAddTransaction
    );

    connect(
        ui->btnEditTransaction,
        &QPushButton::clicked,
        this,
        &MainWindow::handleEditTransaction
    );

    connect(
        ui->btnRemoveTransaction,
        &QPushButton::clicked,
        this,
        &MainWindow::handleRemoveTransaction
    );
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    const int rightMargin = 25;

    ui->lblVersion->move(
        ui->frameHeader->width()
            - ui->lblVersion->width()
            - rightMargin,
        ui->lblVersion->y()
    );
}

void MainWindow::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);

    const int rightMargin = 25;

    ui->lblVersion->move(
        ui->frameHeader->width()
            - ui->lblVersion->width()
            - rightMargin,
        ui->lblVersion->y()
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

    displayTransaction(transaction);
}

void MainWindow::displayTransaction(const Transaction& transaction)
{
    ui->tableTransactions->insertRow(0);

    QString typeText = (transaction.getType() == TransactionType::Income)
        ? "Receita" : "Despesa";

    QColor typeColor = (transaction.getType() == TransactionType::Income)
        ? QColor("#34D399")
        : QColor("#FB7185");

    auto* descriptionItem = new QTableWidgetItem(
        QString::fromStdString(transaction.getDescription())
    );

    descriptionItem->setData(Qt::UserRole, transaction.getId());

    ui->tableTransactions->setItem(0, 0, descriptionItem);

    ui->tableTransactions->setItem(
        0, 1,
        new QTableWidgetItem(typeText)
    );

    ui->tableTransactions->setItem(
        0, 2,
        new QTableWidgetItem(QString::number(transaction.getAmount(), 'f', 2))
    );

    ui->tableTransactions->setItem(
        0, 3,
        new QTableWidgetItem(QString::fromStdString(transaction.getDate()))
    );

    for (int column = 0; column < 4; ++column) {
        ui->tableTransactions->item(0, column)->setForeground(typeColor);

        ui->tableTransactions->item(0, column)->setTextAlignment(
            Qt::AlignVCenter | Qt::AlignLeft
        );
    }

    ui->tableTransactions->item(0, 2)->setTextAlignment(
        Qt::AlignVCenter | Qt::AlignRight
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
        displayTransaction(transaction);
    }

    updateSummary();
}

void MainWindow::handleEditTransaction()
{
    const int selectedRow =
        ui->tableTransactions->currentRow();

    if (selectedRow < 0) {
        QMessageBox::information(
            this,
            "Editar transação",
            "Selecione uma transação para editar."
        );
        return;
    }

    const int transactionId =
        ui->tableTransactions->item(selectedRow, 0)
            ->data(Qt::UserRole).toInt();

    auto it = std::find_if(
        transactions.begin(),
        transactions.end(),
        [transactionId](const Transaction& transaction) {
            return transaction.getId() == transactionId;
        }
    );

    if (it == transactions.end()) {
        QMessageBox::warning(
            this,
            "Erro",
            "Não foi possível localizar a transação."
        );
        return;
    }

    TransactionDialog dialog(*it, this);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    it->setDescription(dialog.getDescription());
    it->setType(dialog.getType());
    it->setAmount(dialog.getAmount());
    it->setDate(dialog.getDate());

    storage.save(transactions);

    totalIncome = 0.0;
    totalExpense = 0.0;

    ui->tableTransactions->setRowCount(0);

    for (const Transaction& transaction : transactions) {
        if (transaction.getType() == TransactionType::Income) {
            totalIncome += transaction.getAmount();
        } else {
            totalExpense += transaction.getAmount();
        }

        displayTransaction(transaction);
    }

    updateSummary();
}

void MainWindow::handleRemoveTransaction()
{
    const int selectedRow =
        ui->tableTransactions->currentRow();

    if (selectedRow < 0) {
        QMessageBox::information(
            this,
            "Excluir transação",
            "Selecione uma transação para excluir."
        );
        return;
    }

    const int transactionId =
        ui->tableTransactions->item(selectedRow, 0)
            ->data(Qt::UserRole).toInt();

    auto it = std::find_if(
        transactions.begin(),
        transactions.end(),
        [transactionId](const Transaction& transaction) {
            return transaction.getId() == transactionId;
        }
    );

    if (it == transactions.end()) {
        QMessageBox::warning(
            this,
            "Erro",
            "Não foi possível localizar a transação."
        );
        return;
    }

    const auto confirmation = QMessageBox::question(
        this,
        "Excluir transação",
        QString("Tem certeza de que deseja excluir a transação \"%1\"?")
            .arg(QString::fromStdString(it->getDescription())),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );

    if (confirmation != QMessageBox::Yes) {
        return;
    }

    transactions.erase(it);

    storage.save(transactions);

    totalIncome = 0.0;
    totalExpense = 0.0;

    ui->tableTransactions->setRowCount(0);

    for (const Transaction& transaction : transactions) {
        if (transaction.getType() == TransactionType::Income) {
            totalIncome += transaction.getAmount();
        } else {
            totalExpense += transaction.getAmount();
        }

        displayTransaction(transaction);
    }

    updateSummary();
}

MainWindow::~MainWindow()
{
    delete ui;
}
