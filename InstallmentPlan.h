#ifndef INSTALLMENTPLAN_H
#define INSTALLMENTPLAN_H

#include <string>
#include <cstdint>
#include <QDate>

#include "Transaction.h"
#include "PaymentFrequency.h"

enum class InstallmentStatus {
    Active,
    Completed,
    Canceled
};

class InstallmentPlan {

public:
    int getRemainingInstallments() const;

    std::int64_t getRemainingAmount() const;

    std::int64_t getInstallmentAmount(int installmentNumber) const;

    bool isCompleted() const;

    bool registerPayment();

    void cancel();

    QDate calculateDueDate(int installmentNumber) const;

    InstallmentPlan(
    int id,
    const std::string& description,
    TransactionType type,
    std::int64_t totalAmount,
    int totalInstallments,
    const QDate& startDate,
    PaymentFrequency frequency
);

private:
    int id;
    std::string description;

    TransactionType type;
    InstallmentStatus status;
    PaymentFrequency frequency;

    std::int64_t totalAmount;
    int totalInstallments;
    int paidInstallments;

    QDate startDate;
    QDate nextDueDate;
};

#endif