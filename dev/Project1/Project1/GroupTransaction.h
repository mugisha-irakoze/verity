#pragma once
#include "Expense.h"
class GroupTransaction :
    public Expense
{
private:
    std::string _groupId;
    std::vector<long long> _shares;
public:
    GroupTransaction(
        const std::string& userId,
        const std::string& transactionName,
        const std::string& transactionDescription,
        long long amount,
        ExpenseCategory category,
        const std::string& payee,
        const std::string& groupId,
        const std::vector<long long>& shares
    );

    // A constructor to reconstruct the groupTransactions
    GroupTransaction(
        const std::string& transactionId,
        const std::string& userId,
        const std::string& transactionName,
        const std::string& transactionDescription,
        const bool isRecurring,
        const long long amount,
        TransactionStatus transactionStatus,
        const std::string& createdAt,
        const std::string& updatedAt,
        ExpenseCategory category,
        const std::string& payee,
        const std::string& groupId,
        const std::vector<long long>& shares
    );
    const std::string& GroupID() const;
    const std::vector<long long>& Shares() const;
};

