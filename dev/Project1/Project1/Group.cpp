#include "Group.h"
#include "Helper.h"

Group::Group(const std::string& name, const std::string& userId) : _name(name), _groupId(Helper::GenerateID("grp")), _userId(userId), _createdAt(Helper::NowIsoTimestamp())
{
	_members.push_back(userId);
}

Group::Group(
	const std::string& groupId, 
	const std::string& userId, 
	const std::string& name, 
	const std::vector<std::string>& members, 
	const std::vector<std::string>& pendingMembers, 
	const std::string& createdAt, 
	const std::string& updatedAt
) : 
	_groupId(groupId),
	_userId(userId),
	_name(name),
	_members(members),
	_pendingMembers(pendingMembers),
	_createdAt(createdAt),
	_updatedAt(updatedAt)
{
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

void Group::RemoveInvitation(const std::string& userEmail)
{
	for (size_t i = 0;i < _pendingMembers.size(); i++) {
		if (_pendingMembers[i] == userEmail) {
			_members.erase(_members.begin() + i);
			break;
		}
	}
}

void Group::JoinGroup(const std::string& userId, const std::string& userEmail)
{
	_members.push_back(userId);
	RemoveInvitation(userEmail);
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

const std::string& Group::UserID() const
{
	return _userId;
}

const std::string& Group::CreatedAt() const
{
	return _createdAt;
}

const std::string& Group::UpdatedAt() const
{
	return _updatedAt;
}
