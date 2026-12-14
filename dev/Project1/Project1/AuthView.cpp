#include "AuthView.h"
#include "Console.h"
#include "Helper.h"

namespace AuthView {
	LoginInput PromptLogin()
	{
		return {
			Console::PromptEmail("Email"),
			Console::PromptPassword("Password")
		};
	}
	RegistrationInput PromptRegistration()
	{
		return {
			Console::PromptText("Full Name"),
			Console::PromptEmail("Email"),
			Console::PromptPassword("Password")
		};
	}
	bool ConfirmLogout()
	{
		return Console::PromptConfirm("Are you sure you want to logout?");
	}
}