#include "GroupController.h"
#include "Console.h"
#include <iostream>

GroupController::GroupController(std::vector<Group*>& groups, User*& activeUser) :
	_groups(groups), _activeUser(activeUser)
{
}

void GroupController::CreateGroup()
{
	if (_activeUser == nullptr) return;
	Console::PrintHeader("Verity - Create Group");

	const std::string name = Console::PromptText("Group name");

	Group* group = new Group(name, _activeUser->UserID());

	_groups.push_back(group);

	Console::PrintSuccess("Successfully Created Group");
}

int GroupController::SelectGroup(
	const std::string& title,
	const std::vector<Group*>& selectFrom) const
{
	if (selectFrom.empty())
		return -1;

	std::vector<std::string> options;
	options.reserve(selectFrom.size());

	for (const auto& group : selectFrom)
	{
		options.push_back(group->GroupName());
	}

	const int choice = Console::PromptChoice(title, options);

	if (choice < 1 ||
		static_cast<std::size_t>(choice) > selectFrom.size())
	{
		return -1;
	}

	return choice - 1;
}

Group* GroupController::SelectedGroup(
	const std::string& title,
	const std::vector<Group*>& selectFrom) const
{
	const int index = SelectGroup(title, selectFrom);

	if (index < 0)
		return nullptr;

	return selectFrom[index];
}

std::vector<Group*> GroupController::MyGroups() const
{
	if (_activeUser == nullptr)
		return {};

	std::vector<Group*> myGroups;

	const std::string& userId = _activeUser->UserID();

	for (const auto& group : _groups)
	{
		if (group == nullptr)
			continue;

		const auto& members = group->Members();

		if (std::find(
			members.begin(),
			members.end(),
			userId
		) != members.end())
		{
			myGroups.push_back(group);
		}
	}

	return myGroups;
}

void GroupController::ShowMyGroups(const AuthController& authController) const
{
	const auto groups = MyGroups();

	if (groups.empty())
	{
		Console::PrintInfo(
			"You are not a member of any group."
		);
		return;
	}

	Console::PrintHeader("Verity - My Groups");

	for (const auto& group : groups)
	{
		std::cout << Console::Colorize("Group Name: ",Console::ColorRole::Muted) << Console::Colorize(
			group->GroupName(),
			Console::ColorRole::Brand
		) << '\n';

		std::cout << Console::Colorize("Members: ",	Console::ColorRole::Muted) << group->Members().size() << '\n';

		for (const auto& userId : group->Members())
		{
			const auto* user = authController.GetUserByID(userId);

			if (user == nullptr)
			{
				std::cout << Console::Colorize("  - Unkown user", Console::ColorRole::Warning) << '\n';
				continue;
			}

			std::cout << "  - " << user->FullName();

			if (userId == _activeUser->UserID())
				std::cout << " (You)";

			std::cout << '\n';
		}

		std::cout << '\n';
	}
}

void GroupController::InviteToGroup() const
{
	int groupIndex = SelectGroup("Choose group", {});

	if (groupIndex < 0) {
		Console::PrintInfo("You are not a member of any group");
		return;
	}
	const std::string email = Console::PromptEmail("Enter user email");

	std::vector<Group*> myGroups = MyGroups();
	Group* selected = myGroups[groupIndex];
	
	if (!Console::PromptConfirm("Are you sure you want to invite a user with email " + email + " this group?")) {
		return;
	}

	selected->AddMember(email);

	Console::PrintSuccess("If the user exist they have been invited, pending join confirmation.");
}

void GroupController::JoinGroup() const
{
	// a vector to accomodate groups the current user is invited in
	std::vector<Group*> groups;
	for (const auto& group : _groups) {
		for (const auto& invitedEmail : group->PendingInvitations()) {
			if (invitedEmail == _activeUser->UserEmail()) {
				groups.push_back(group);
			}
		}
	}
	if (groups.empty()) {
		Console::PrintInfo("You were not invited in any group");
		return;
	}

	int choice = SelectGroup("Choose a group to join", groups);

	Group* selected = groups[choice];

	if (!Console::PromptConfirm("Confirm you want to join selected group.")) return;

	selected->JoinGroup(_activeUser->UserID(), _activeUser->UserEmail());

	Console::PrintSuccess("You have successfully Joined the group.");
}
