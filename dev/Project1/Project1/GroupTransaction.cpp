#include "GroupTransaction.h"

GroupTransaction::GroupTransaction(
	const std::string& userId, 
	const std::string& transactionName, 
	const std::string& transactionDescription, 
	long long amount, 
	ExpenseCategory category, 
	const std::string& payee, 
	const std::string& groupId) : Expense(
		userId, 
		transactionName, 
		transactionDescription, 
		amount, 
		category, 
		payee ), _groupId(groupId)
{
}

const std::string& GroupTransaction::GroupID() const
{
	return _groupId;
}
