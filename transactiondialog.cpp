#include "TransactionDialog.h"
#include "ui_transactiondialog.h"
#include <QPushButton>
#include <QMessageBox>


TransactionDialog::TransactionDialog(QWidget *parent) : QDialog(parent), ui(new Ui::TransactionDialog) {
    ui->setupUi(this);

    connect(
       ui->btnAddTransaction,
       &QPushButton::clicked,
       this,
       &TransactionDialog::handleAddTransaction
    );
}

std::string TransactionDialog::getDescription() const
{
    return ui->txtDescription->text().toStdString();
}

TransactionType TransactionDialog::getType() const
{
    return ui->cmbType->currentIndex() == 0
        ? TransactionType::Income
        : TransactionType::Expense;
}

double TransactionDialog::getAmount() const
{
    return ui->spnAmount->value();
}

std::string TransactionDialog::getDate() const
{
    return ui->dateTransaction->date().toString("dd/MM/yyyy").toStdString();
}

bool TransactionDialog::validateForm() const
{
    if (ui->txtDescription->text().trimmed().isEmpty()) {
        return false;
    }

    if (ui->spnAmount->value() <= 0) {
        return false;
    }

    return true;
}

void TransactionDialog::handleAddTransaction()
{
    if (!validateForm()) {
        QMessageBox::warning(
            this,
            "Dados inválidos",
            "Preencha a descrição e informe um valor maior que zero."
        );

        return;
    }

    accept();
}

TransactionDialog::~TransactionDialog()
{
    delete ui;
}