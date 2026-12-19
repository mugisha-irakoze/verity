#include "GroupTransactionController.h"
#include "ExpenseView.h"
#include "Helper.h"

GroupTransactionController::GroupTransactionController(
	std::vector<Transaction*>& transactions, 
	User*& activeUser, 
	std::vector<GroupTransaction*>& groupTransactions
) : ExpenseController(transactions, activeUser), _groupTransactions(groupTransactions)
{
}

void GroupTransactionController::CreateGroupExpense(const GroupController& groupController)
{
	if (_activeUser == nullptr) return;

	Group* group = groupController.SelectedGroup("Select a group");

	const auto input = ExpenseView::PromptExpense();

	GroupTransaction* groupTransaction = new GroupTransaction(
		_activeUser->UserID(),
		input.name,
		input.description,
		input.amount,
		input.category,
		input.payee,
		group->GroupID(),
		Helper::SplitCentsEqually(input.amount, group->Members().size())
	);

	groupTransaction->Recurring(input.isRecurring);
	_groupTransactions.push_back(groupTransaction);

	// create a transaction record for each member
	size_t index = 0;
	for (const auto& member : group->Members()) {
		Expense* expense = new Expense(
			member,
			input.name + " (" + group->GroupName() + ") expense",
			input.description,
			groupTransaction->Shares()[index],
			input.category,
			input.payee
		);

		expense->Recurring(input.isRecurring);

		// push the transaction in the transactions vector
		_transactions.push_back(expense);

		index++;
	}

	Console::PrintSuccess("A Group Transaction successfully created and the bill splitted");

}
