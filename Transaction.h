#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction {
private:
    int id;
    std::string description;
    double amount;
    int type;

public:
    void setId(int id) {
        if (id < 0)
            return;

        this->id = id;
    }

    void setDescription(std::string description) {
        this->description = description;
    }

    void setAmount(double value) {
        if (value <= 0) {
            return;
        }

        amount = value;
    }
};

#endif