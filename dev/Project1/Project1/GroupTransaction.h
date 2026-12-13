#pragma once
#include "Expense.h"
class GroupTransaction :
    public Expense
{
private:
    std::string _groupId;
public:
    GroupTransaction(
        const std::string& userId,
        const std::string& transactionName,
        const std::string& transactionDescription,
        long long amount,
        ExpenseCategory category,
        const std::string& payee,
        const std::string& groupId
    );
    const std::string& GroupID() const;
};

