#pragma once
#include <string>
#include "Income.h"

namespace IncomeView {
	struct IncomeInput {
		std::string name;
		std::string description;
		long long amount;
		std::string source;
		IncomeCategory category;
		bool isRecurring;
	};

	IncomeInput PromptIncome();
}

