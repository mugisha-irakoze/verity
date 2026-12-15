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
};

