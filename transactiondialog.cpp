//
// Created by Admin on 17/12/2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_TransactionDialog.h" resolved

#include "TransactionDialog.h"
#include "ui_transactiondialog.h"


TransactionDialog::TransactionDialog(QWidget *parent) : QDialog(parent), ui(new Ui::TransactionDialog) {
    ui->setupUi(this);
}

TransactionDialog::~TransactionDialog() {
    delete ui;
}
