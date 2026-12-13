#pragma once
#include "Menu.h"
#include "AuthController.h"
#include "TransactionController.h"
#include "IncomeController.h"
#include "ExpenseController.h"
#include "BudgetController.h"
#include "GroupController.h"
#include "GroupTransaction.h"
#include "GroupTransactionController.h"

class App
{
public:
	App();

	void Run();

	~App();

private:
	// App Data
	std::vector<Transaction*> _transactions;
	std::vector<GroupTransaction*> _groupTransactions;
	std::vector<Budget*> _budgets;
	std::vector<Group*> _groups;
	std::vector<User*> _users;

	// current session
	User* _activeUser = nullptr;

	// Controllers
	AuthController _authController;
	TransactionController _transactionController;
	IncomeController _incomeController;
	ExpenseController _expenseController;
	BudgetController _budgetController;
	GroupController _groupController;
	GroupTransactionController _groupTransactionController;

	// A method that delegates the actions
	void ExecuteMenuAction(MenuAction action);
	void AboutVerity();
};

