#include "C2.h"

#include <string>
#include <unordered_map>
#include <array>
#include <iostream>

using Entry = std::pair<int, int>;

std::string Day1C2::Solve(const std::vector<std::string>& Input) const
{
	std::unordered_map<int, int> numberMap;

	for (const std::string& line : Input)
	{
		int number = std::stoi(line);
		numberMap[number]++;
	}

	std::array<Entry, 3> bottom;
	bottom.fill({0, std::numeric_limits<int>::max()});
	for (const Entry& entry : numberMap)
	{
		Entry candidate{ entry.first, entry.second };

		for (Entry& bottomEntry : bottom)
		{
			if (candidate.second < bottomEntry.second)
			{
				std::swap(candidate, bottomEntry);
			}
		}
	}

	for (const Entry& entry : bottom)
	{
		std::cout << entry.first << std::endl;
	}
	int total = bottom[0].first * bottom[1].first * bottom[2].first;

	return std::to_string(total);
}
