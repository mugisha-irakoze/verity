#include "GroupTransaction.h"

GroupTransaction::GroupTransaction(
	const std::string& userId, 
	const std::string& transactionName, 
	const std::string& transactionDescription, 
	long long amount, 
	ExpenseCategory category, 
	const std::string& payee, 
	const std::string& groupId,
	const std::vector<long long>& shares) : Expense(
		userId, 
		transactionName, 
		transactionDescription, 
		amount, 
		category, 
		payee ), _groupId(groupId), _shares(shares)
{
}

const std::string& GroupTransaction::GroupID() const
{
	return _groupId;
}

const std::vector<long long>& GroupTransaction::Shares() const
{
	return _shares;
}
