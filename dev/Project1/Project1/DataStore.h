#pragma once
#include "AppData.h"
class DataStore
{
public:
	void Save(const AppData& data);
	void Load(AppData& data);

private:
	void SaveUsers(const std::vector<User*>& users);
	void LoadUsers(std::vector<User*>& users);

	void SaveGroups(const std::vector<Group*>& groups);
	void LoadGroups(std::vector<Group*>& groups);

	void SaveTransactions(const std::vector<Transaction*>& transactions);
	void LoadTransactions(std::vector<Transaction*>& transactions);

	void SaveBudgets(const std::vector<Budget*>& budgets);
	void LoadBudgets(std::vector<Budget*>& budgets);

	void SaveGroupTransactions(const std::vector<GroupTransaction*>& groupTransactions);
	void LoadGroupTransactions(std::vector<GroupTransaction*>& groupTransactions);
};

