
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <string>

#include "Transaction.h"
#include "TransactionDialog.h"

#include <vector>
#include "TransactionStorage.h"

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    std::vector<Transaction> transactions;
    TransactionStorage storage{"transactions.txt"};
    int nextTransactionId = 1;

    double totalIncome = 0.0;
    double totalExpense = 0.0;

    void handleAddTransaction();

    void addTransaction(
        const std::string& description,
        TransactionType type,
        double amount,
        const std::string& date
    );
    void displayTransaction(
        const std::string& description,
        TransactionType type,
        double amount,
        const std::string& date
    );

    void updateSummary();
    void loadTransactions();
};

#endif
