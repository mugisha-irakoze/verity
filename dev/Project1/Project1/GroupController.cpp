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

Group* GroupController::SelectedGroup(
	const std::string& title) const
{
	return SelectedGroup(title, MyGroups());
}

std::vector<Group*> GroupController::MyGroups() const
{
	if (_activeUser == nullptr)
		return {};

	// a vector to hold groups the auth user belongs in
	std::vector<Group*> myGroups;

	const std::string& userId = _activeUser->UserID();

	for (const auto& group : _groups)
	{
		// guard against nullptr
		if (group == nullptr)
			continue;

		const auto& members = group->Members();

		if (std::find(members.begin(),	members.end(), userId) != members.end())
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
	if (_activeUser == nullptr)
		return;

	Group* selected = SelectedGroup("Choose a group");

	if (selected == nullptr)
	{
		Console::PrintInfo("No group selected or available.");
		return;
	}
	const std::string email =
		Console::PromptEmail("Enter user email");

	if (email == _activeUser->UserEmail())
	{
		Console::PrintError("You cannot invite yourself.");
		return;
	}

	const auto& invitations = selected->PendingInvitations();

	if (std::find(invitations.begin(),invitations.end(),email) != invitations.end())
	{
		Console::PrintError("This user already has a pending invitation.");
		return;
	}

	if (!Console::PromptConfirm("Invite " + email + " to " + selected->GroupName() + "?"))
	{
		return;
	}

	selected->AddMember(email);

	Console::PrintSuccess("Invitation created successfully.");
}

void GroupController::JoinGroup() const
{
	if (_activeUser == nullptr)	return;

	// a vector to hold groups invited to
	std::vector<Group*> groups;

	const std::string& email = _activeUser->UserEmail();
	const std::string& userId = _activeUser->UserID();

	for (const auto& group : _groups)
	{
		if (group == nullptr) continue;

		const auto& invitations = group->PendingInvitations();
		const auto& members = group->Members();

		// check if the current is a member or is invited
		const bool isInvited = std::find(invitations.begin(), invitations.end(), email) != invitations.end();
		const bool isMember = std::find(members.begin(), members.end(),	userId) != members.end();

		if (isInvited && !isMember)
		{
			groups.push_back(group);
		}
	}

	if (groups.empty())
	{
		Console::PrintInfo("You have no pending group invitations.");
		return;
	}

	Group* selected = SelectedGroup(
		"Choose a group to join",
		groups
	);

	if (selected == nullptr)
		return;

	if (!Console::PromptConfirm("Are you sure you want to join " + selected->GroupName() + "?"))
		return;

	selected->JoinGroup(userId, email);

	Console::PrintSuccess("You have successfully joined " +	selected->GroupName() + ".");
}
