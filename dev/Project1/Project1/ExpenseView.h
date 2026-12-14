#pragma once
#include "Expense.h"
#include <string>
namespace ExpenseView
{
	struct ExpenseInput {
		std::string name;
		std::string description;
		long long amount;
		std::string payee;
		ExpenseCategory category;
		bool isRecurring;
	};

	ExpenseInput PromptExpense();
};

