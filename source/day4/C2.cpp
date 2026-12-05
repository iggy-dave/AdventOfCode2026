#include "C2.h"

#include <string>
#include "utils.h"

std::string Day4C2::Solve(const std::vector<std::string>& Input)
{
	std::string barcode;

	for (const std::string line : Input)
	{
		barcode += Utils::Trim(line);
	}

	return std::to_string(GetMinimumInstructions(barcode));
}

int Day4C2::GetMinimumInstructions(const std::string& barcode)
{
	const int length = static_cast<int>(barcode.size());

	for (int patternLength = 1; patternLength <= length; ++patternLength)
	{
		std::string pattern(patternLength, '?');
		bool valid = true;

		for (int i = 0; i < length; ++i)
		{
			const char colour = barcode[i];

			if (colour == '?')
				continue;

			char& instruction = pattern[i % patternLength];

			if (instruction == '?')
			{
				instruction = colour;
			}
			else if (instruction != colour)
			{
				valid = false;
				break;
			}
		}

		if (valid)
			return patternLength;
	}

	return length;
}
