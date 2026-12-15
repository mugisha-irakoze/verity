#include "DataStore.h"
#include <fstream>
#include <filesystem>

void DataStore::Save(const AppData& data)
{
	std::filesystem::create_directories("Data");

	SaveUsers(data.users);
}

void DataStore::Load(AppData& data)
{
	LoadUsers(data.users);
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
