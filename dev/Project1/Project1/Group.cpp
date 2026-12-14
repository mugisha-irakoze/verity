#include "Group.h"
#include "Helper.h"

Group::Group(const std::string& name, const std::string& userId) : _name(name), _groupId(Helper::GenerateID("grp")), _userId(userId), _createdAt(Helper::NowIsoTimestamp())
{
	_members.push_back(userId);
}

const std::vector<std::string>& Group::Members() const
{
	return _members;
}

const std::vector<std::string>& Group::PendingInvitations() const
{
	return _pendingMembers;
}

void Group::AddMember(const std::string& userEmail)
{
	_pendingMembers.push_back(userEmail);
	_updatedAt = Helper::NowIsoTimestamp();
}

void Group::JoinGroup(const std::string& userId)
{
	_members.push_back(userId);
	_updatedAt = Helper::NowIsoTimestamp();
}

const std::string& Group::AdminID() const
{
	return _userId;
}

const std::string& Group::GroupName() const
{
	return _name;
}

const std::string& Group::GroupID() const
{
	return _groupId;
}
