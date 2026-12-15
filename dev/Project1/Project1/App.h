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
#include "AppData.h"
#include "DataStore.h"

class App
{
public:
	App();

	void Run();

	~App() = default;

private:
	// App Data

	AppData _data;
	DataStore _dataStore;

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

