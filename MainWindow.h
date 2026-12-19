
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QResizeEvent>
#include <QShowEvent>

#include "Transaction.h"
#include "TransactionDialog.h"
#include "GradientBackground.h"
#include "TransactionStorage.h"

#include <vector>
#include <string>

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

protected:
    void resizeEvent(QResizeEvent *event) override;
    void showEvent(QShowEvent *event) override;

private:
    Ui::MainWindow *ui;

    GradientBackground *gradientBackground;

    std::vector<Transaction> transactions;
    TransactionStorage storage{"transactions.txt"};
    int nextTransactionId = 1;

    double totalIncome = 0.0;
    double totalExpense = 0.0;

    void handleAddTransaction();
    void handleEditTransaction();
    void handleRemoveTransaction();


    void addTransaction(
        const std::string& description,
        TransactionType type,
        double amount,
        const std::string& date
    );

    void displayTransaction(const Transaction& transaction);

    void updateSummary();
    void loadTransactions();
    void refreshTransactionsView();
};

#endif
