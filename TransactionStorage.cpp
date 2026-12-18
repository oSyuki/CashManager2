#include "TransactionStorage.h"

#include <fstream>
#include <iomanip>

TransactionStorage::TransactionStorage(const std::string& filePath)
    : filePath(filePath)
{
}

bool TransactionStorage::save(
    const std::vector<Transaction>& transactions
) const {
    std::ofstream file(filePath);

    if (!file.is_open()) {
        return false;
    }

    for (const Transaction& transaction : transactions) {
        file
            << transaction.getId() << ' '
            << static_cast<int>(transaction.getType()) << ' '
            << transaction.getAmount() << ' '
            << std::quoted(transaction.getDescription()) << ' '
            << std::quoted(transaction.getDate()) << '\n';
    }

    return file.good();
}

    std::vector<Transaction> TransactionStorage::load() const
    {
        std::vector<Transaction> transactions;
        std::ifstream file(filePath);

        if (!file.is_open()) {
            return transactions;
        }

        int id;
        int typeValue;
        double amount;
        std::string description;
        std::string date;

        while (file >> id >> typeValue >> amount
                    >> std::quoted(description)
                    >> std::quoted(date)) {

            if (id < 0 || amount <= 0 || (typeValue != 0 && typeValue != 1)) {
                continue;
            }

            Transaction transaction;

            transaction.setId(id);
            transaction.setDescription(description);
            transaction.setAmount(amount);

            transaction.setType(
                typeValue == 0
                    ? TransactionType::Income
                    : TransactionType::Expense
            );

            transaction.setDate(date);

        transactions.push_back(transaction);
            }

    return transactions;
}
