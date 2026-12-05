#include "C1.h"

#include <string>

std::string Day4C1::Solve(const std::vector<std::string>& Input)
{
	uint64_t total = 0;

	for(const std::string line : Input) 
	{
		total += GetMinimumInstructions(line);
	}

	return std::to_string(total);
}

int Day4C1::GetMinimumInstructions(const std::string& barcode)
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
