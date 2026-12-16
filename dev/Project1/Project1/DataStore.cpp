#include "DataStore.h"
#include <fstream>
#include <filesystem>

void DataStore::Save(const AppData& data)
{
	std::filesystem::create_directories("Data");

	SaveUsers(data.users);
	SaveGroups(data.groups);
}

void DataStore::Load(AppData& data)
{
	LoadUsers(data.users);
	LoadGroups(data.groups);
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
}
