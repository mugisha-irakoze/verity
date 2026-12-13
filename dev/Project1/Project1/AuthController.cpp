#include "AuthController.h"
#include "Console.h"
#include "Helper.h"
#include "AuthView.h"

AuthController::AuthController(std::vector<User*>& users, User*& activeUser) :
	_users(users), _activeUser(activeUser)
{

}

// A method that gets User details for registration

void AuthController::RegisterUser()
{
	Console::PrintHeader("Create Account");

	while (true)
	{
		// get info from the user
		const auto input = AuthView::PromptRegistration();

		// add the user to the users list after checking if the email is not in use by another user
		if (GetUser(input.email) == nullptr) {
			_users.push_back(new User(input.fullName, input.email, Helper::HashPassword(input.password)));
			Console::PrintSuccess("Registration Successful.");
			return;
		}

		Console::PrintError("Email is Taken, use a different email addresses.");
	}
}

// Login Method
void AuthController::LoginUser()
{
	// Get user details
	const auto input = AuthView::PromptLogin();

	// Check if the users email exists in the users vector and the password matches
	const auto user = GetUser(input.email);

	if (user != nullptr && Helper::VerifyPassword(input.password, user->Password())) {
		// set the session
		_activeUser = user;
		Console::PrintSuccess("Logged In Successfully");
		return;
	}
	// Error out incorrect credentials
	Console::PrintError("Incorrect email/password.");
}

// A method that destroy the session by setting the _activeUser to nullptr
void AuthController::Logout()
{
	if (AuthView::ConfirmLogout()) {
		_activeUser = nullptr;
		Console::PrintSuccess("Logged Out successfully");
	}
}

// Private Utility method to Fetch the user associated with an email adress supplied
User* AuthController::GetUser(const std::string& email) const
{
	for (const auto& user : _users) {
		if (user->UserEmail() == email) {
			return user;
		}
	}

	return nullptr;
}

User* AuthController::GetUserByID(const std::string& userID) const
{
	for (const auto& user : _users) {
		if (user->UserID() == userID) {
			return user;
		}
	}

	return nullptr;
}
