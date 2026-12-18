
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

enum class TransactionType {
    Income,
    Expense
};

class Transaction {
private:
    int id = 0;
    std::string description;
    double amount = 0.0;
    TransactionType type = TransactionType::Income;
    std::string date;

public:
    void setId(int id) {
        if (id < 0)
            return;

        this->id = id;
    }

    void setDescription(const std::string& description) {
        this->description = description;
    }

    void setAmount(double amount) {
        if (amount <= 0)
            return;

        this->amount = amount;
    }

    void setType(TransactionType type) {
        this->type = type;
    }

    void setDate(const std::string& date) {
        this->date = date;
    }

    int getId() const {
        return id;
    }

    const std::string& getDescription() const {
        return description;
    }

    double getAmount() const {
        return amount;
    }

    TransactionType getType() const {
        return type;
    }

    const std::string& getDate() const {
        return date;
    }
};

#endif
