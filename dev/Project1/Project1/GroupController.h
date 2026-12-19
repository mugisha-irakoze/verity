#pragma once
#include <vector>
#include "Group.h"
#include "User.h"
#include "AuthController.h"

class GroupController
{
private:
	std::vector<Group*>& _groups;
	User*& _activeUser;

public:
	GroupController(std::vector<Group*>& _groups, User*& activeUser);

	void CreateGroup();

	int SelectGroup(const std::string& title, const std::vector<Group*>& selectFrom) const;

	Group* SelectedGroup(const std::string& title, const std::vector<Group*>& selectFrom) const;

	// An overload that defaults to MyGroups groups
	Group* SelectedGroup(const std::string& title) const;

	std::vector<Group*> MyGroups() const;

	void ShowMyGroups(const AuthController& authController) const;

	void InviteToGroup() const;

	void JoinGroup() const;
};

