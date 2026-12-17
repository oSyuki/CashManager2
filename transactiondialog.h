//
// Created by Admin on 17/12/2026.
//

#ifndef CASHMANAGER2_TRANSACTIONDIALOG_H
#define CASHMANAGER2_TRANSACTIONDIALOG_H

#include <QDialog>


QT_BEGIN_NAMESPACE

namespace Ui {
    class TransactionDialog;
}

QT_END_NAMESPACE

class TransactionDialog : public QDialog {
    Q_OBJECT

public:
    explicit TransactionDialog(QWidget *parent = nullptr);

    ~TransactionDialog() override;

private:
    Ui::TransactionDialog *ui;
};


#endif //CASHMANAGER2_TRANSACTIONDIALOG_H
