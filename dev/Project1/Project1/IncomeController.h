#pragma once
#include "TransactionController.h"
#include "Income.h"
class IncomeController :
    public TransactionController
{
public:
    IncomeController(std::vector<Transaction*>& transactions, User*& activeUser);

    void RecordIncome();

    void ViewIncomes();

    Income* SelectIncome(const std::string& title) const;

    void UpdateIncome();

    void DeleteIncome();
};

