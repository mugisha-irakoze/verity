#pragma once
#include <string>
#include <vector>
class Group
{
public:
	Group(const std::string& name, const std::string& userId);
	const std::vector<std::string>& Members() const;
	const std::vector<std::string>& PendingInvitations() const;
	void JoinGroup(const std::string& userId);
	void AddMember(const std::string& userEmail);
	const std::string& AdminID() const;
	const std::string& GroupName() const;
	const std::string& GroupID() const;
private:
	std::string _groupId;
	std::string _userId;
	std::string _name;
	std::vector<std::string> _members;
	std::vector<std::string> _pendingMembers;
	std::string _createdAt;
	std::string _updatedAt;
};

