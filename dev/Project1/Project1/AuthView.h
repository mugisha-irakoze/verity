#pragma once
#include <string>

namespace AuthView {
	struct LoginInput {
		std::string email;
		std::string password;
	};

	struct RegistrationInput {
		std::string fullName;
		std::string email;
		std::string password;
	};

	LoginInput PromptLogin();

	RegistrationInput PromptRegistration();

	bool ConfirmLogout();
}