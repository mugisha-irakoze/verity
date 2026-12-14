#include "ExpenseView.h"
#include "Console.h"
#include "Labels.h"

namespace ExpenseView {
	ExpenseInput PromptExpense()
	{
		std::string transactionName = Console::PromptText("Expense Name", true, 2, 50);
		std::string transactionDescription = Console::PromptText("Expense Description", true, 10, 255);
		long long amount = Console::PromptMoneyCents("Amount");

		std::string payee = Console::PromptText(
			"Payee / Merchant", true, 2, 100
		);

		int choice = Console::PromptChoice("Expense Category", Labels::ExpenseCategories, false);

		// convert the choice int to expected ExpenseCategory enum type
		ExpenseCategory category = static_cast<ExpenseCategory>(choice - 1);

		// // Get User choose to make the expense recurring or not 
		bool isRecurring = Console::PromptConfirm("Is this a monthly recurring expense?");

		return {
			transactionName,
			transactionDescription,
			amount,
			payee,
			category,
			isRecurring
		};
	}
}