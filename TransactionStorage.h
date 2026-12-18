#ifndef TRANSACTIONSTORAGE_H
#define TRANSACTIONSTORAGE_H

#include "Transaction.h"

#include <vector>
#include <string>

class TransactionStorage {

private:
    std::string filePath;

public:
    explicit TransactionStorage(const std::string& filePath);

    bool save(const std::vector<Transaction>& transactions) const;

    std::vector<Transaction> load() const;
};

#endif
