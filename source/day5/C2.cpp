#include "C2.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cstdint>
#include <cstdlib>

using Number = uint64_t;
using ButtonFunc = std::function<Number(Number)>;

ButtonFunc Day5C2::ParseButton(const std::string& input)
{
	// Remove surrounding square brackets.
	const std::string instruction = input.substr(1, input.size() - 2);

	if (instruction == "bksp")
	{
		return [](Number value)
			{
				return value / 10;
			};
	}

	if (instruction == "oct")
	{
		return [](Number value)
			{
				std::ostringstream stream;
				stream << std::oct << value;

				return std::stoull(stream.str());
			};
	}

	if (instruction[0] == '*')
	{
		const Number multiplier = std::stoull(instruction.substr(1));

		return [multiplier](Number value)
			{
				return value * multiplier;
			};
	}

	if (instruction[0] == '/')
	{
		const Number divisor = std::stoull(instruction.substr(1));

		return [divisor](Number value)
			{
				return value / divisor;
			};
	}

	const size_t arrow = instruction.find("->");

	if (arrow != std::string::npos)
	{
		const char from = instruction[0];
		const char to = instruction[arrow + 2];

		return [from, to](Number value)
			{
				std::string str = std::to_string(value);
				std::replace(str.begin(), str.end(), from, to);
				return std::stoull(str);
			};
	}

	// Append digits.
	const Number number = std::stoull(instruction);

	Number multiplier = 1;

	for (size_t i = 0; i < instruction.size(); ++i)
	{
		multiplier *= 10;
	}

	return [number, multiplier](Number value)
		{
			return value * multiplier + number;
		};
}

Number Day5C2::ParseInstructions(const std::vector<ButtonFunc>& buttons)
{
	std::unordered_set<Number> visited{ 0 };
	std::vector<Number> current{ 0 };

	Number total = 0;

	while(!current.empty())
	{
		std::vector<Number> next;

		for (const Number value : current)
		{
			for (const ButtonFunc& button : buttons)
			{
				const Number result = button(value);

				if(std::to_string(result).length() <= 4)
				{
					if (visited.insert(result).second)
					{
						total += result;
						next.push_back(result);
					}
				}
			}
		}

		current = std::move(next);

		if (current.empty())
			break;
	}

	return total;
}

std::string Day5C2::Solve(const std::vector<std::string>& Input)
{
	std::vector<ButtonFunc> buttons;
	std::istringstream stream(Input[0]);
	std::string button;

	while (stream >> button)
	{
		buttons.push_back(ParseButton(button));
	}

	Number total = ParseInstructions(buttons);

	return std::to_string(total);
}
