#include "IncomeController.h"
#include "Income.h"
#include "Console.h"
#include "Helper.h"
#include <iostream>
#include "IncomeView.h"
#include "Labels.h"
IncomeController::IncomeController(std::vector<Transaction*>& transactions, User*& activeUser) :
	TransactionController(transactions, activeUser)
{
}

void IncomeController::RecordIncome()
{
	if (_activeUser == nullptr) return; // validate session for safety

	// Get User to Input the transaction details
	const auto input = IncomeView::PromptIncome();

	// create a transaction on the heap using the constructor
	Income* income = new Income(
		_activeUser->UserID(),
		input.name,
		input.description,
		input.amount,
		input.category,
		input.source
	);

	income->Recurring(input.isRecurring);

	// push the income in the transactions vector
	_transactions.push_back(income);

	Console::PrintSuccess("Income Created Successfully");
}

void IncomeController::ViewIncomes()
{
	Console::PrintHeader("My Incomes");
	// get the stats
	TransactionStats stats = GetTransactionStats();

	Helper::PrintTransactions(stats.income.transactions);

	// Print Total Completed Income
	std::cout << Console::Colorize("Total Completed Income:  ", Console::ColorRole::Muted)
		<< Colorize(
			Helper::FormatCurrency(stats.income.completedTotal),
			Console::ColorRole::Success
		) << '\n';
	// Expected Income
	std::cout << Console::Colorize("Expected Income:   ", Console::ColorRole::Muted)
		<< Console::Colorize(
			Helper::FormatCurrency(stats.income.pendingTotal),
			Console::ColorRole::Success
		) << '\n';
}

Income* IncomeController::SelectIncome(const std::string& title) const
{
	const TransactionStats stats = GetTransactionStats();

	const auto& incomes = stats.income.transactions;

	std::vector<Income*> eligibleIncomes;
	std::vector<std::string> options;

	eligibleIncomes.reserve(incomes.size());
	options.reserve(incomes.size());

	// Collect eligible incomes and their corresponding options
	for (Transaction* transaction : incomes)
	{
		if (transaction == nullptr) continue;

		if (transaction->GetTransactionStatus() !=
			TransactionStatus::COMPLETED) continue;

		Income* income = dynamic_cast<Income*>(transaction);

		if (income == nullptr) continue;

		eligibleIncomes.push_back(income);

		options.push_back(
			income->TransactionName() + " - " +
			Helper::FormatCurrency(income->Amount())
		);
	}

	if (eligibleIncomes.empty())
	{
		Console::PrintInfo("You have no completed incomes");
		return;
	}

	// Select income
	const int choice = Console::PromptChoice(
		title, options, false
	);

	if (choice < 1 ||
		static_cast<std::size_t>(choice) > eligibleIncomes.size())
		return;

	return eligibleIncomes[choice - 1];
}

void IncomeController::UpdateIncome()
{
	if (_activeUser == nullptr) return;

	Console::PrintHeader("Verity - Update Income");

	Income* selected = SelectIncome("Choose an income to update");

	// Display existing income details
	Console::PrintHeader("Current Income Details");
	Console::PrintTable(
		{ "Field", "Current Value" },
		{
			{"Transaction ID", selected->TransactionID()},
			{"Name", selected->TransactionName()},
			{"Description", selected->TransactionDescription()},
			{"Amount", Helper::FormatCurrency(selected->Amount())},
			{"Source", selected->source()},
			{"Category", Labels::IncomeCategories[
				static_cast<std::size_t>(selected->Category())
			]},
			{"Recurring", selected->IsRecurring() ? "Yes" : "No"},
			{"Created At", selected->CreatedAt()},
			{"Updated At", selected->UpdatedAt()}
		}
	);

	// Collect updated values

	const auto input = IncomeView::PromptIncome();

	// Confirm changes before modifying the object
	if (!Console::PromptConfirm("Save changes to this income?"))
	{
		Console::PrintInfo("Income update cancelled.");
		return;
	}

	selected->TransactionName(input.name);
	selected->TransactionDescription(input.description);
	selected->Amount(input.amount);
	selected->Source(input.source);
	selected->Category(input.category);
	selected->Recurring(input.isRecurring);

	Console::PrintSuccess("Income updated successfully.");
}

void IncomeController::DeleteIncome()
{
	Console::PrintHeader("Verity - Delete Income");

	const TransactionStats stats = GetTransactionStats();

	std::vector<Transaction*> incomes = stats.income.transactions;

	if (incomes.empty()) {
		Console::PrintInfo("You have no saved Incomes");
		return;
	}
	std::vector<std::string> options;
	options.reserve(incomes.size());
	for (const auto& income : incomes) {
		options.push_back(income->TransactionName() + "-" + Helper::FormatCurrency(income->Amount()));
	}

	int choice = Console::PromptChoice("Choose an income to delete", options);

	if (!Console::PromptConfirm("Are you sure you want to delete selected income?"))
	{
		Console::PrintInfo("Deletion cancelled.");
	}

	incomes.erase(incomes.begin() + choice - 1);
	Console::PrintSuccess("Income deleted successfully.");
}
