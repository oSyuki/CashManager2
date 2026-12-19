#include "InstallmentPlan.h"

#include <stdexcept>

InstallmentPlan::InstallmentPlan(
    int id,
    const std::string& description,
    TransactionType type,
    std::int64_t totalAmount,
    int totalInstallments,
    const QDate& startDate,
    PaymentFrequency frequency
)
    : id(id),
      description(description),
      type(type),
      status(InstallmentStatus::Active),
      frequency(frequency),
      totalAmount(totalAmount),
      totalInstallments(totalInstallments),
      paidInstallments(0),
      startDate(startDate),
      nextDueDate(startDate)
{
    if (id <= 0) {
        throw std::invalid_argument("Invalid installment ID.");
    }

    if (description.empty()) {
        throw std::invalid_argument("Description cannot be empty.");
    }

    if (totalAmount <= 0) {
        throw std::invalid_argument("Total amount must be greater than zero.");
    }

    if (totalInstallments <= 0) {
        throw std::invalid_argument("Total installments must be greater than zero.");
    }

    if (!startDate.isValid()) {
        throw std::invalid_argument("Start date is invalid.");
    }

    if (type != TransactionType::Income &&
    type != TransactionType::Expense) {
        throw std::invalid_argument("Invalid transaction type.");
    }

    if (frequency != PaymentFrequency::Weekly &&
        frequency != PaymentFrequency::Biweekly &&
        frequency != PaymentFrequency::Monthly &&
        frequency != PaymentFrequency::Quarterly &&
        frequency != PaymentFrequency::Semiannual &&
        frequency != PaymentFrequency::Annual) {
        throw std::invalid_argument("Invalid payment frequency.");
    }
}


std::int64_t InstallmentPlan::getInstallmentAmount(int installmentNumber) const
{
    if (installmentNumber < 1 || installmentNumber > totalInstallments) {
        throw std::out_of_range("Invalid installment number.");
    }

    std::int64_t baseAmount = totalAmount / totalInstallments;
    std::int64_t remainder = totalAmount % totalInstallments;

    if (installmentNumber <= remainder) {
        baseAmount++;
    }

    return baseAmount;
}

int InstallmentPlan::getRemainingInstallments() const
{
    return totalInstallments - paidInstallments;
}

std::int64_t InstallmentPlan::getRemainingAmount() const
{
    std::int64_t paidAmount = 0;

    for (int i = 1; i <= paidInstallments; i++) {
        paidAmount += getInstallmentAmount(i);
    }

    return totalAmount - paidAmount;
}
