#include "AppInfo.h"
#include "Console.h"
#include <iostream>

void AppInfo::AboutVerity(const int userCount)
{
	Console::PrintHeader("About Verity");

	std::cout << Console::Colorize(
		"\nClarity. Transparency. Accountability.",
		Console::ColorRole::Brand
	) << "\n\n";

	std::cout
		<< "Verity is a personal and collaborative finance management\n"
		<< "application designed to help individuals and groups manage\n"
		<< "their finances in one place.\n\n";

	std::cout << Console::Colorize("Core Features\n\n", Console::ColorRole::Brand);

	std::cout
		<< "  - Personal income and expense management\n"
		<< "  - Financial summaries and transaction insights\n"
		<< "  - Budget planning and spending monitoring\n"
		<< "  - Collaborative group finance management\n"
		<< "  - Shared expenses and debt settlements\n"
		<< "  - Recurring transaction tracking\n"
		<< "  - Persistent local data storage\n\n";

	std::cout << Console::Colorize("Application Information\n\n", Console::ColorRole::Brand);

	std::cout
		<< "Version:          1.0.0\n"
		<< "Developer:        Mugisha Germain Irakoze\n"
		<< "Developed in:     C++\n"
		<< "Established:      December 2026\n"
		<< "Registered Users: "
		<< Console::Colorize(std::to_string(userCount), Console::ColorRole::Brand) << '\n';

	std::cout << "\n\n";

	std::cout << Console::Colorize("Take control of your finances. Together.", Console::ColorRole::Brand) << '\n';

	Console::Pause("Press Enter to return...");
	Console::ClearScreen();
}