#pragma once
#include "ExpenseController.h"
#include "GroupTransaction.h"
#include "GroupController.h"

class GroupTransactionController :
    public ExpenseController
{
private:
    std::vector<GroupTransaction*>& _groupTransactions;
public:
    GroupTransactionController(
        std::vector<Transaction*>& transactions, 
        User*& activeUser, 
        std::vector<GroupTransaction*>& groupTransactions
    );

    void CreateGroupExpense(const GroupController& groupController);
};

