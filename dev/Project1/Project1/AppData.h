#pragma once
#include <vector>
#include "User.h"
#include "Group.h"
#include "Transaction.h"
#include "Budget.h"
#include "GroupTransaction.h"
#include "Income.h"

struct AppData
{
	std::vector<Transaction*> transactions;
	std::vector<GroupTransaction*> groupTransactions;
	std::vector<Budget*> budgets;
	std::vector<Group*> groups;
	std::vector<User*> users;

	AppData() = default;

	// prevent accidental copying of owned pointers
	AppData(const AppData&) = delete;
	AppData& operator=(const AppData&) = delete;

	void Clear();

	~AppData();
};

