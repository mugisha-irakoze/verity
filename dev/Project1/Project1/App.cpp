#include "App.h"
#include "Console.h"
#include "Helper.h"
#include <iostream>


App::App() : 
	_authController(_data.users, _activeUser), 
	_incomeController(_data.transactions, _activeUser),
	_transactionController(_data.transactions, _activeUser),
	_expenseController(_data.transactions, _activeUser),
	_budgetController(_data.budgets, _activeUser, _data.transactions),
	_groupController(_data.groups, _activeUser),
	_groupTransactionController(_data.transactions, _activeUser, _data.groupTransactions)
{
}

void App::Run()
{
	_dataStore.Load(_data);
	bool running = true;

	while (true) {
		const MenuAction action = Menu::StartMenu(_activeUser);

		if (action == MenuAction::Exit) {
			break;
		}

		ExecuteMenuAction(action);
	}
}

// Handle already implemented MenuAction
void App::ExecuteMenuAction(MenuAction action)
{
	switch (action)
	{
	case MenuAction::None:
		break;
	case MenuAction::Login:
		_authController.LoginUser();
		break;
	case MenuAction::Register:
		_authController.RegisterUser();
		_dataStore.Save(_data);
		break;
	case MenuAction::About:
		AboutVerity();
		break;
	case MenuAction::FinancialSummary:
		_transactionController.FinancialSummary();
		break;
	case MenuAction::RecentTransactions:
		_transactionController.RecentTransactions();
		break;
	case MenuAction::ViewIncomes:
		_incomeController.ViewIncomes();
		break;
	case MenuAction::AddIncome:
		_incomeController.RecordIncome();
		_dataStore.Save(_data);
		break;
	case MenuAction::UpdateIncome:
		_incomeController.UpdateIncome();
		_dataStore.Save(_data);
		break;
	case MenuAction::RemoveIncome:
		_incomeController.DeleteIncome();
		_dataStore.Save(_data);
		break;
	case MenuAction::MyExpenses:
		_expenseController.ViewExpenses();
		break;
	case MenuAction::AddExpense:
		_expenseController.RecordExpense(_budgetController.GetBudgetStats());
		_dataStore.Save(_data);
		break;
	case MenuAction::UpdateExpense:
		_expenseController.UpdateExpense();
		_dataStore.Save(_data);
		break;
	case MenuAction::RemoveExpense:
		_expenseController.DeleteExpense();
		_dataStore.Save(_data);
		break;
	case MenuAction::MyBudgets:
		_budgetController.ViewBudgets();
		break;
	case MenuAction::CreateBudget:
		_budgetController.CreateBudget();
		_dataStore.Save(_data);
		break;
	case MenuAction::ViewBudgetDetails:
		_budgetController.DisplayBudgetDetails();
		break;
	case MenuAction::UpdateBudget:
		_budgetController.UpdateBudget();
		_dataStore.Save(_data);
		break;
	case MenuAction::RemoveBudget:
		_budgetController.DeleteBudget();
		_dataStore.Save(_data);
		break;
	case MenuAction::ListMyGroups:
		_groupController.ShowMyGroups(_authController);
		break;
	case MenuAction::CreateGroup:
		_groupController.CreateGroup();
		_dataStore.Save(_data);
		break;
	case MenuAction::AddMember:
		_groupController.InviteToGroup();
		_dataStore.Save(_data);
		break;
	case MenuAction::PendingInvitations:
		_groupController.JoinGroup();
		_dataStore.Save(_data);
		break;
	case MenuAction::RecordGroupTransaction:
		_groupTransactionController.CreateGroupExpense(_groupController);
		_dataStore.Save(_data);
		break;
	case MenuAction::Logout:
		_authController.Logout();
		break;
	case MenuAction::Exit:
		break;
	default:
		break;
	}
}

void App::AboutVerity()
{
	Console::PrintHeader("About Verity");
	Console::PrintInfo("Verity tracks personal and group finances");
	std::cout << "Trusted by " << Console::Colorize(std::to_string(_data.users.size()), Console::ColorRole::Brand) << " Individuals.";
}