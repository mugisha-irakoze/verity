#include "User.h"
#include "Helper.h"

User::User(const std::string& fullName, const std::string& userEmail, const std::string& password)
	: _userId(Helper::GenerateID("usr")), 
	_fullName(fullName), _userEmail(userEmail), 
	_password(password), _createdAt(Helper::NowIsoTimestamp())
{
}

User::User(
	const std::string& userId, 
	const std::string& fullName, 
	const std::string& userEmail, 
	const std::string& passwordHash, 
	const std::string& createdAt, 
	const std::string& updatedAt
) : 
	_userId(userId),
	_fullName(fullName),
	_userEmail(userEmail),
	_password(passwordHash),
	_createdAt(createdAt),
	_updatedAt(updatedAt)
{
}

const std::string& User::UserID() const
{
	return _userId;
}

void User::FullName(const std::string& fullName)
{
	_fullName = fullName;
	_updatedAt = Helper::NowIsoTimestamp();
}

const std::string& User::FullName() const
{
	return _fullName;
}

void User::UserEmail(const std::string& userEmail)
{
	_userEmail = userEmail;
	_updatedAt = Helper::NowIsoTimestamp();
}

const std::string& User::UserEmail() const
{
	return _userEmail;
}

void User::Password(const std::string& password)
{
	_password = password;
	_updatedAt = Helper::NowIsoTimestamp();
}

std::string User::CreatedAt() const
{
	return _createdAt;
}

std::string User::UpdatedAt() const
{
	return _updatedAt;
}

std::string User::Password() const
{
	return _password;
}
