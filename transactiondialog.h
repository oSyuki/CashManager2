
#ifndef CASHMANAGER2_TRANSACTIONDIALOG_H
#define CASHMANAGER2_TRANSACTIONDIALOG_H

#include <QDialog>
#include <string>
#include "Transaction.h"

QT_BEGIN_NAMESPACE

namespace Ui {
    class TransactionDialog;
}

QT_END_NAMESPACE

class TransactionDialog : public QDialog {
    Q_OBJECT

public:
    explicit TransactionDialog(QWidget *parent = nullptr);

    TransactionDialog(
        const Transaction& transaction,
        QWidget *parent = nullptr
    );

    ~TransactionDialog() override;

    std::string getDescription() const;
    TransactionType getType() const;
    double getAmount() const;
    std::string getDate() const;

private:
    Ui::TransactionDialog *ui;

    bool validateForm() const;

    void handleAddTransaction();
};

#endif
