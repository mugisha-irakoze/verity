#include "DataStore.h"
#include <fstream>
#include <filesystem>

void DataStore::Save(const AppData& data)
{
	std::filesystem::create_directories("Data");

	SaveUsers(data.users);
	SaveGroups(data.groups);
	SaveTransactions(data.transactions);
	SaveBudgets(data.budgets);
	SaveGroupTransactions(data.groupTransactions);
}

void DataStore::Load(AppData& data)
{
	LoadUsers(data.users);
	LoadGroups(data.groups);
	LoadTransactions(data.transactions);
	LoadBudgets(data.budgets);
	LoadGroupTransactions(data.groupTransactions);
}

void DataStore::SaveUsers(const std::vector<User*>& users)
{
	std::filesystem::create_directories("Data");

	std::ofstream file("Data/users.dat", std::ios::binary);

	if (!file)
		throw std::runtime_error("Failed to open users file");

	uint32_t count = static_cast<uint32_t>(users.size());
	file.write(reinterpret_cast<const char*>(&count), sizeof(count));

	for (const auto* user : users) {
		const std::string fields[] = {
			user->UserID(),
			user->FullName(),
			user->UserEmail(),
			user->Password(),
			user->CreatedAt(),
			user->UpdatedAt()
		};

		for (const auto& field : fields) {
			uint32_t length = static_cast<uint32_t>(field.size());
			// write the string length
			file.write(reinterpret_cast<const char*>(&length), sizeof(length));

			// write the string content
			file.write(field.data(), length);
		}
	}

	file.close();

	if (!file)
		throw std::runtime_error("failed to save users");

}

void DataStore::LoadUsers(std::vector<User*>& users)
{
	const std::string path = "Data/users.dat";

	// Check if first application launch
	if (!std::filesystem::exists(path))
		return;

	std::ifstream file(path, std::ios::binary);

	if (!file)
		throw std::runtime_error("Failed to open users file");

	uint32_t count{};

	file.read(reinterpret_cast<char*>(&count), sizeof(count));

	//reserve the memory
	users.reserve(count);

	for (uint32_t i = 0;i < count;i++) {
		std::string fields[6];
		for (auto& field : fields) {
			uint32_t length{};

			// read string length
			file.read(reinterpret_cast<char*>(&length), sizeof(length));

			// Allocate space for the string
			field.resize(length);

			// Read the string content
			file.read(field.data(), length);
		}

		// reconstruct the existing user
		users.push_back(
			new User(
				fields[0],
				fields[1],
				fields[2],
				fields[3],
				fields[4],
				fields[5]
			)
		);
	}

	file.close();
	if (!file)
		throw std::runtime_error("Unable to save to file");
}

void DataStore::SaveGroups(const std::vector<Group*>& groups)
{
	std::filesystem::create_directory("Data");

	std::ofstream file("Data/groups.dat", std::ios::binary);

	if (!file)
		throw std::runtime_error("Unable to open groups file");

	uint32_t count = static_cast<uint32_t>(groups.size());
	file.write(reinterpret_cast<const char*>(&count), sizeof(count));

	for (const auto* group : groups) {
		const std::string fields[] = {
			group->GroupID(),
			group->UserID(),
			group->GroupName(),
			group->CreatedAt(),
			group->UpdatedAt()
		};

		for (const auto& field : fields) {
			//save the length of the field
			const uint32_t length = static_cast<uint32_t>(field.size());
			file.write(reinterpret_cast<const char*>(&length), sizeof(length));

			// save the value
			file.write(field.data(), length);
		}

		const std::vector<std::string> members = group->Members();
		// write to file the number of members in the group
		const uint32_t membersCount = static_cast<uint32_t>(members.size());
		file.write(reinterpret_cast<const char*>(&membersCount), sizeof(membersCount));

		for (const auto& member : members) {
			const uint32_t length = static_cast<uint32_t>(member.size());
			file.write(reinterpret_cast<const char*>(&length), sizeof(length));

			file.write(member.data(), length);
		}

		const std::vector<std::string> pendingInvitations = group->PendingInvitations();
		// write to file the number of members in the group
		const uint32_t pendingCount = static_cast<uint32_t>(pendingInvitations.size());
		file.write(reinterpret_cast<const char*>(&pendingCount), sizeof(pendingCount));

		for (const auto& invitation : pendingInvitations) {
			const uint32_t length = static_cast<uint32_t>(invitation.size());
			file.write(reinterpret_cast<const char*>(&length), sizeof(length));

			file.write(invitation.data(), length);
		}
	}
	file.close();
}

void DataStore::LoadGroups(std::vector<Group*>& groups)
{
	const std::string path = "Data/groups.dat";

	if (!std::filesystem::exists(path))
		return;
	std::ifstream file(path, std::ios::binary);

	if (!file)
		throw std::runtime_error("Unable to open groups file");

	// read the number of groups
	uint32_t count{};
	file.read(reinterpret_cast<char*>(&count), sizeof(count));

	groups.reserve(count);
	
	for (uint32_t i = 0;i < count;i++) {
		std::string fields[5];
		for (auto& field : fields) {
			uint32_t length{};
			file.read(reinterpret_cast<char*>(&length), sizeof(length));
			field.resize(length);
			file.read(field.data(), length);
		}

		// read the members
		uint32_t membersCount{};
		file.read(reinterpret_cast<char*>(&membersCount), sizeof(membersCount));

		std::vector<std::string> members;
		members.reserve(membersCount);

		for (uint32_t i = 0;i < membersCount;i++) {
			uint32_t length{};
			std::string member;
			file.read(reinterpret_cast<char*>(&length), sizeof(length));
			member.resize(length);
			file.read(member.data(), length);
			members.push_back(member);
		}

		// read the invitations
		uint32_t pendingCount{};
		file.read(reinterpret_cast<char*>(&pendingCount), sizeof(pendingCount));

		std::vector<std::string> pendingInvitations;
		pendingInvitations.reserve(pendingCount);

		for (uint32_t i = 0;i < pendingCount;i++) {
			uint32_t length{};
			std::string pendingMembers;
			file.read(reinterpret_cast<char*>(&length), sizeof(length));
			pendingMembers.resize(length);
			file.read(pendingMembers.data(), length);
			pendingInvitations.push_back(pendingMembers);
		}

		groups.push_back(
			new Group(
				fields[0],
				fields[1],
				fields[2],
				members,
				pendingInvitations,
				fields[3],
				fields[4]
			)
		);
	}
	file.close();
}

void DataStore::SaveTransactions(const std::vector<Transaction*>& transactions)
{
	std::filesystem::create_directory("Data");

	std::ofstream file("Data/transactions.dat", std::ios::binary);
	if (!file)
		throw std::runtime_error("Unable to open transactions file");

	const uint32_t count = static_cast<uint32_t>(transactions.size());
	file.write(reinterpret_cast<const char*>(&count), sizeof(count));

	for (const auto* transaction : transactions) {
		if (!transaction)
			continue;

		const uint32_t rawType = static_cast<uint32_t>(transaction->GetTransactionType());
		file.write(reinterpret_cast<const char*>(&rawType), sizeof(rawType));

		const uint32_t rawStatus = static_cast<uint32_t>(transaction->GetTransactionStatus());
		file.write(reinterpret_cast<const char*>(&rawStatus), sizeof(rawStatus));

		uint32_t category = 0;
		std::string payeeOrSource;

		if (transaction->GetTransactionType() == TransactionType::EXPENSE) {
			const auto* expense = dynamic_cast<const Expense*>(transaction);
			if (!expense)
				throw std::runtime_error("Transaction marked EXPENSE is not an Expense");

			category = static_cast<uint32_t>(expense->Category());
			payeeOrSource = expense->Payee();
		}
		else if (transaction->GetTransactionType() == TransactionType::INCOME) {
			const auto* income = dynamic_cast<const Income*>(transaction);
			if (!income)
				throw std::runtime_error("Transaction marked INCOME is not an Income");

			category = static_cast<uint32_t>(income->Category());
			payeeOrSource = income->source();
		}
		else {
			throw std::runtime_error("Unknown TransactionType encountered while saving");
		}

		file.write(reinterpret_cast<const char*>(&category), sizeof(category));

		const uint32_t psLength = static_cast<uint32_t>(payeeOrSource.size());
		file.write(reinterpret_cast<const char*>(&psLength), sizeof(psLength));
		if (psLength > 0)
			file.write(payeeOrSource.data(), psLength);

		const std::string fields[] = {
			transaction->TransactionID(),
			transaction->UserID(),
			transaction->TransactionName(),
			transaction->TransactionDescription(),
			std::to_string(transaction->IsRecurring()),
			std::to_string(transaction->Amount()),
			transaction->CreatedAt(),
			transaction->UpdatedAt()
		};

		for (const auto& field : fields) {
			const uint32_t length = static_cast<uint32_t>(field.size());
			file.write(reinterpret_cast<const char*>(&length), sizeof(length));
			if (length > 0)
				file.write(field.data(), length);
		}
	}

	file.close();
	if (!file)
		throw std::runtime_error("Unable to write to file");
}

void DataStore::LoadTransactions(std::vector<Transaction*>& transactions)
{
	const std::string path = "Data/transactions.dat";
	if (!std::filesystem::exists(path))
		return;

	std::ifstream file(path, std::ios::binary);
	if (!file)
		throw std::runtime_error("Unable to open transactions file for reading");

	uint32_t count = 0;
	if (!file.read(reinterpret_cast<char*>(&count), sizeof(count)))
		return;

	transactions.reserve(transactions.size() + count);

	for (uint32_t i = 0; i < count; i++) {
		uint32_t rawType = 0;
		uint32_t rawStatus = 0;
		uint32_t category = 0;
		uint32_t psLength = 0;
		std::string payeeOrSource;

		if (!file.read(reinterpret_cast<char*>(&rawType), sizeof(rawType)))
			break;
		if (!file.read(reinterpret_cast<char*>(&rawStatus), sizeof(rawStatus)))
			break;
		if (!file.read(reinterpret_cast<char*>(&category), sizeof(category)))
			break;

		if (!file.read(reinterpret_cast<char*>(&psLength), sizeof(psLength)))
			break;
		payeeOrSource.resize(psLength);
		if (psLength > 0 && !file.read(payeeOrSource.data(), psLength))
			break;

		std::string fields[8];
		bool readOk = true;
		for (auto& field : fields) {
			uint32_t length = 0;
			if (!file.read(reinterpret_cast<char*>(&length), sizeof(length))) {
				readOk = false;
				break;
			}
			field.resize(length);
			if (length > 0 && !file.read(field.data(), length)) {
				readOk = false;
				break;
			}
		}
		if (!readOk)
			break;

		const auto transactionType = static_cast<TransactionType>(rawType);
		const auto transactionStatus = static_cast<TransactionStatus>(rawStatus);

		if (transactionType == TransactionType::EXPENSE) {
			transactions.push_back(
				new Expense(
					fields[0],
					fields[1],
					fields[2],
					fields[3],
					fields[4] == "1",
					std::stoll(fields[5]),
					transactionStatus,
					fields[6],
					fields[7],
					static_cast<ExpenseCategory>(category),
					payeeOrSource
				)
			);
		}
		else if (transactionType == TransactionType::INCOME) {
			transactions.push_back(
				new Income(
					fields[0],
					fields[1],
					fields[2],
					fields[3],
					fields[4] == "1",
					std::stoll(fields[5]),
					transactionStatus,
					fields[6],
					fields[7],
					static_cast<IncomeCategory>(category),
					payeeOrSource
				)
			);
		}
	}

	file.close();
}

void DataStore::SaveBudgets(const std::vector<Budget*>& budgets)
{
	std::filesystem::create_directory("Data");

	std::ofstream file("Data/budgets.dat", std::ios::binary);
	if (!file)
		throw std::runtime_error("Unable to open the budget file");

	const uint32_t count = static_cast<uint32_t>(budgets.size());
	file.write(reinterpret_cast<const char*>(&count), sizeof(count));

	for (const auto* budget : budgets) {
		const std::string fields[] = {
			budget->BudgetID(),
			budget->UserID(),
			budget->Name(),
			std::to_string(
				static_cast<uint32_t>(budget->Category())
			), // storing expense category as string
			std::to_string(budget->Limit()),// storing limit as string
			budget->StartDate(),
			budget->EndDate(),
			budget->CreatedAt(),
			budget->UpdatedAt()
		};

		for (const auto& field : fields) {
			const uint32_t length = static_cast<uint32_t>(field.length());
			file.write(reinterpret_cast<const char*>(&length), sizeof(length));
			
			file.write(field.data(), length);
		}
	}

	file.close();
	if (!file)
		throw std::runtime_error("Failure saving budgets");
}

void DataStore::LoadBudgets(std::vector<Budget*>& budgets)
{
	const std::string path = "Data/budgets.dat";
	if (!std::filesystem::exists(path))
		return;

	std::ifstream file(path, std::ios::binary);

	if (!file)
		throw std::runtime_error("Could not open file for reading");

	// reconstruct the vector
	uint32_t count{};
	file.read(reinterpret_cast<char*>(&count), sizeof(count));

	budgets.reserve(count);
	for (uint32_t i = 0; i < count; i++) {
		std::string fields[9];

		for (auto& field : fields) {
			uint32_t length{};
			file.read(reinterpret_cast<char*>(&length), sizeof(length));
			field.resize(length);
			file.read(field.data(), length);
		}

		budgets.push_back(
			new Budget(
				fields[0],
				fields[1],
				fields[2],
				static_cast<ExpenseCategory>(std::stoi(fields[3])),
				std::stoll(fields[4]),
				fields[5],
				fields[6],
				fields[7],
				fields[8]
			)
		);
	}
	file.close();
}

void DataStore::SaveGroupTransactions(const std::vector<GroupTransaction*>& groupTransactions)
{
	std::filesystem::create_directory("Data");

	std::ofstream file("Data/groupTransactions.dat", std::ios::binary);
	
	if (!file)
		throw std::runtime_error("Could not open groupTransactions file");

	const uint32_t count = static_cast<uint32_t>(groupTransactions.size());
	file.write(reinterpret_cast<const char*>(&count), sizeof(count));

	for (auto* groupTransaction : groupTransactions) {
		const std::string fields[] = {
			groupTransaction->TransactionID(),
			groupTransaction->UserID(),
			groupTransaction->TransactionName(),
			groupTransaction->TransactionDescription(),
			std::to_string(static_cast<int>(groupTransaction->IsRecurring())),
			std::to_string(groupTransaction->Amount()),
			std::to_string(static_cast<int>(groupTransaction->GetTransactionStatus())),
			groupTransaction->CreatedAt(),
			groupTransaction->UpdatedAt(),
			std::to_string(static_cast<int>(groupTransaction->Category())),
			groupTransaction->Payee(),
			groupTransaction->GroupID()
		};
		
		for (const auto& field : fields) {
			const uint32_t length = static_cast<uint32_t>(field.size());
			file.write(reinterpret_cast<const char*>(&length), sizeof(length));

			file.write(field.data(), length);
		}
		const std::vector<long long> shares = groupTransaction->Shares();
		uint32_t sharesCount = static_cast<uint32_t>(shares.size());
		file.write(reinterpret_cast<const char*>(&sharesCount), sizeof(sharesCount));

		for (uint32_t i = 0; i < sharesCount; i++) {
			const std::string share = std::to_string(shares[i]);
			const uint32_t shareLength = static_cast<uint32_t>(share.size());

			file.write(reinterpret_cast<const char*>(&shareLength), sizeof(shareLength));
			file.write(share.data(), shareLength);
		}

	}

	file.close();
}

void DataStore::LoadGroupTransactions(std::vector<GroupTransaction*>& groupTransactions)
{
	const std::string path = "Data/groupTransactions.dat";

	if (!std::filesystem::exists(path))
		return;

	std::ifstream file(path, std::ios::binary);
	if (!file)
		throw std::runtime_error("The groupTransactions file does not exist");

	uint32_t count{};
	file.read(reinterpret_cast<char*>(&count), sizeof(count));

	groupTransactions.reserve(count);
	for (uint32_t i = 0; i < count;i++) {
		std::string fields[12];
		for (auto& field : fields) {
			uint32_t length{};
			file.read(reinterpret_cast<char*>(&length), sizeof(length));
			field.resize(length);
			file.read(field.data(), length);
		}

		uint32_t sharesCount{};
		file.read(reinterpret_cast<char*>(&sharesCount), sizeof(sharesCount));
		std::vector<long long> shares;
		shares.reserve(sharesCount);

		for (uint32_t i = 0; i < sharesCount; i++) {
			uint32_t shareLength{};
			std::string share;
			file.read(reinterpret_cast<char*>(&shareLength), sizeof(shareLength));
			// read into share
			share.resize(shareLength);
			file.read(share.data(), shareLength);

			shares.push_back(std::stoll(share));
		}

		groupTransactions.push_back(
			new GroupTransaction(
				fields[0],
				fields[1],
				fields[2],
				fields[3],
				fields[4] == "1",
				std::stoll(fields[5]),
				static_cast<TransactionStatus>(std::stoi(fields[6])),
				fields[7],
				fields[8],
				static_cast<ExpenseCategory>(std::stoi(fields[9])),
				fields[10],
				fields[11],
				shares
			)
		);
	}

	file.close();
}


