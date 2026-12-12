#include "IncomeView.h"
#include "Console.h"
#include "Labels.h"

namespace IncomeView {
	IncomeInput PromptIncome()
	{
		std::string transactionName = Console::PromptText("Income Name", true, 2, 50);
		std::string transactionDescription = Console::PromptText("Income Description", true, 10, 255);
		long long amount = Console::PromptMoneyCents("Amount");
		std::string source = Console::PromptText(
			"Income Source", true, 2, 100
		);

		int choice = Console::PromptChoice(
			"Income Category", Labels::IncomeCategories, false
		);
		// convert the choice to expected IncomeCategory enum
		IncomeCategory category = static_cast<IncomeCategory>(choice - 1);

		// Get User choose to make the transaction recurring or not
		bool isRecurring = Console::PromptConfirm(
			"Is this a monthly recurring income?"
		);

		return {
			transactionName,
			transactionDescription,
			amount,
			source,
			category,
			isRecurring
		};
	}
}