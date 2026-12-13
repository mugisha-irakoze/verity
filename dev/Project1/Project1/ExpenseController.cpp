#include "ExpenseController.h"
#include "Expense.h"
#include "Console.h"
#include "Helper.h"
#include <iostream>
#include "BudgetRules.h"
#include "Labels.h"
#include "ExpenseView.h"

ExpenseController::ExpenseController(std::vector<Transaction*>& transactions, User*& activeUser) :
	TransactionController(transactions, activeUser)
{

}

void ExpenseController::RecordExpense(const BudgetStats& stats)
{
	if (_activeUser == nullptr) return; // validate session for safety

	// Get User to Input the transaction details

	const auto input = ExpenseView::PromptExpense();

	// Validate Expense against budget

	const BudgetValidation validation = BudgetRules::ValidateExpense(stats, input.category, input.amount);

	if (!validation.allowed) {
		Console::PrintError(validation.message);
		return;
	}

	if (validation.hasBudget)
	{
		Console::PrintHeader("Budget Impact");

		Console::PrintTable(
			{ "Metric", "Amount" },
			{
				{
					"Budget Limit",
					Helper::FormatCurrency(validation.limit)
				},
				{
					"Currently Committed",
					Helper::FormatCurrency(
						validation.spent + validation.pending
					)
				},
				{
					"Available Before Expense",
					Helper::FormatCurrency(validation.available)
				},
				{
					"Proposed Expense",
					Helper::FormatCurrency(input.amount)
				},
				{
					"Projected Spending",
					Helper::FormatCurrency(
						validation.ProjectedSpending()
					)
				},
				{
					"Available After Expense",
					Helper::FormatCurrency(
						validation.ProjectedRemaining()
					)
				}
			}
		);

		if (validation.nearLimit)
		{
			Console::PrintWarning(validation.message);
		}
		else
		{
			Console::PrintInfo(validation.message);
		}
	}

	// Display final expense details before saving
	Console::PrintHeader("Expense Summary");

	Console::PrintTable(
		{ "Field", "Value" },
		{
			{"Name", input.name},
			{"Description", input.description},
			{"Payee", input.payee},
			{"Category", Labels::ExpenseCategories[static_cast<int>(input.category)]},
			{"Amount", Helper::FormatCurrency(input.amount)},
			{"Recurring", input.isRecurring ? "Yes" : "No"}
		}
	);

	if (!Console::PromptConfirm("Confirm and save expense?"))
	{
		Console::PrintInfo("Expense creation cancelled.");
		return;
	}

	// create a transaction on the heap using the constructor
	Expense* expense = new Expense(
		_activeUser->UserID(),
		input.name,
		input.description,
		input.amount,
		input.category,
		input.payee
	);

	expense->Recurring(input.isRecurring);

	// push the transaction in the transactions vector
	_transactions.push_back(expense);

	Console::PrintSuccess("Expense Created Successfully");
}

void ExpenseController::ViewExpenses()
{
	Console::PrintHeader("My Expenses");
	// get the stats
	TransactionStats stats = GetTransactionStats();

	Helper::PrintTransactions(stats.expense.transactions);

	// Print Total Completed Expense
	std::cout << Console::Colorize("Total Completed Expenses:  ", Console::ColorRole::Muted)
		<< Colorize(
			Helper::FormatCurrency(stats.expense.completedTotal),
			Console::ColorRole::Error
		) << '\n';
	// Expected Expense
	std::cout << Console::Colorize("Expected Expense:   ", Console::ColorRole::Muted)
		<< Console::Colorize(
			Helper::FormatCurrency(stats.expense.pendingTotal),
			Console::ColorRole::Error
		) << '\n';
}

void ExpenseController::UpdateExpense()
{
	if (_activeUser == nullptr) return;

	Console::PrintHeader("Verity - Update Expense");

	const TransactionStats stats = GetTransactionStats();

	const auto& expenses = stats.expense.transactions;

	std::vector<Expense*> eligibleExpenses;
	std::vector<std::string> options;

	eligibleExpenses.reserve(expenses.size());
	options.reserve(expenses.size());

	// Collect eligible incomes and their corresponding options
	for (Transaction* transaction : expenses)
	{
		if (transaction == nullptr) continue;

		if (transaction->GetTransactionStatus() !=
			TransactionStatus::COMPLETED) continue;

		Expense* expense = dynamic_cast<Expense*>(transaction);

		if (expense == nullptr) continue;

		eligibleExpenses.push_back(expense);

		options.push_back(
			expense->TransactionName() + " - " +
			Helper::FormatCurrency(expense->Amount())
		);
	}

	if (eligibleExpenses.empty())
	{
		Console::PrintInfo("You have no eligible expenses to update.");
		return;
	}

	// Select income
	const int choice = Console::PromptChoice(
		"Choose an expense to update", options, false
	);

	if (choice < 1 ||
		static_cast<std::size_t>(choice) > eligibleExpenses.size())
		return;

	Expense* selected = eligibleExpenses[choice - 1];

	// Display existing income details
	Console::PrintHeader("Current Expense Details");

	Console::PrintTable(
		{ "Field", "Current Value" },
		{
			{"Transaction ID", selected->TransactionID()},
			{"Name", selected->TransactionName()},
			{"Description", selected->TransactionDescription()},
			{"Amount", Helper::FormatCurrency(selected->Amount())},
			{"Payee/Merchant", selected->Payee()},
			{"Category", Labels::ExpenseCategories[
				static_cast<std::size_t>(selected->Category())
			]},
			{"Recurring", selected->IsRecurring() ? "Yes" : "No"},
			{"Created At", selected->CreatedAt()},
			{"Updated At", selected->UpdatedAt()}
		}
	);

	const auto input = ExpenseView::PromptExpense();

	// Confirm changes before modifying the object
	if (!Console::PromptConfirm("Save changes to this expense?"))
	{
		Console::PrintInfo("Expense update cancelled.");
		return;
	}

	selected->Update(input.name, input.description, input.amount, input.category, input.payee);

	Console::PrintSuccess("Income updated successfully.");
}

void ExpenseController::DeleteExpense()
{
	Console::PrintHeader("Verity - Delete Expense");

	const TransactionStats stats = GetTransactionStats();

	std::vector<Transaction*> expenses = stats.expense.transactions;

	if (expenses.empty()) {
		Console::PrintInfo("You have no saved Expenses");
		return;
	}
	std::vector<std::string> options;
	options.reserve(expenses.size());
	for (const auto& expense : expenses) {
		options.push_back(expense->TransactionName() + "-" + Helper::FormatCurrency(expense->Amount()));
	}

	int choice = Console::PromptChoice("Choose an expense to delete", options);

	if (!Console::PromptConfirm("Are you sure you want to delete selected expense?"))
	{
		Console::PrintInfo("Deletion cancelled.");
	}

	expenses.erase(expenses.begin() + choice - 1);

	Console::PrintSuccess("Expense deleted successfully.");
}