#pragma once

#include <string>
#include <vector>

#include "Income.h"
#include "Expense.h"
#include "BudgetRules.h"

namespace Labels
{
    inline const std::vector<std::string> IncomeCategories = {"Salary", "Business", "Investment", "Gift", "Freelance", "Refund", "Other"};

    inline const std::vector<std::string> ExpenseCategories = {
        "Food",
        "Housing",
        "Transportation",
        "Utilities",
        "Education",
        "Healthcare",
        "Entertainment",
        "Shopping",
        "Subscriptions",
        "Other"
    };

    inline const std::vector<std::string> BudgetStatuses = {"Upcoming", "Active", "Limit Reached", "Exceeded", "Expired"};
    // convert IncomeCategory to string
    inline const std::string& ToString(IncomeCategory category)
    {
        return IncomeCategories.at(
            static_cast<std::size_t>(category)
        );
    }
    // convert ExpenseCategory to string
    inline const std::string& ToString(ExpenseCategory category)
    {
        return ExpenseCategories.at(
            static_cast<std::size_t>(category)
        );
    }
    // convert BudgetStatus to string
    inline const std::string& ToString(BudgetStatus status)
    {
        return BudgetStatuses.at(
            static_cast<std::size_t>(status)
        );
    }
}