#include "AppData.h"

void AppData::Clear()
{
    for (auto* transaction : transactions)
        delete transaction;

    for (auto* transaction : groupTransactions)
        delete transaction;

    for (auto* budget : budgets)
        delete budget;

    for (auto* group : groups)
        delete group;

    for (auto* user : users)
        delete user;

    transactions.clear();
    groupTransactions.clear();
    budgets.clear();
    groups.clear();
    users.clear();
}

AppData::~AppData()
{
    Clear();
}
