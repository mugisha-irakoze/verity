#pragma once
#include <string>
#include <vector>
class Group
{
public:
	Group(const std::string& name, const std::string& userId);

	// Existing Group reconstruction
	Group(
		const std::string& groupId, 
		const std::string& userId, 
		const std::string& name, 
		const std::vector<std::string>& members, 
		const std::vector<std::string>& pendingMembers, 
		const std::string& createdAt, 
		const std::string& updatedAt
	);
	const std::vector<std::string>& Members() const;
	const std::vector<std::string>& PendingInvitations() const;
	void JoinGroup(const std::string& userId, const std::string& userEmail);
	void AddMember(const std::string& userEmail);
	void RemoveInvitation(const std::string& userEmail);
	const std::string& AdminID() const;
	const std::string& GroupName() const;
	const std::string& GroupID() const;
	const std::string& UserID() const;
	const std::string& CreatedAt() const;
	const std::string& UpdatedAt() const;
private:
	std::string _groupId;
	std::string _userId;
	std::string _name;
	std::vector<std::string> _members;
	std::vector<std::string> _pendingMembers;
	std::string _createdAt;
	std::string _updatedAt;
};

