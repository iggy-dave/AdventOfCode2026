#include "C1.h"

#include <string>
#include <unordered_map>
#include <array>
#include <iostream>

using Entry = std::pair<int, int>;

std::string Day1C1::Solve(const std::vector<std::string>& Input) const
{
    std::unordered_map<int, int> numberMap;
    
    for (const std::string& line : Input)
    {
        int number = std::stoi(line);
        numberMap[number]++;
    }

    std::array<Entry, 3> top{};
    for (const Entry& entry : numberMap)
    {
        Entry candidate{entry.first, entry.second};

        for (Entry& topEntry : top) 
        {
            if (candidate.second > topEntry.second) 
            {
                std::swap(candidate, topEntry);
            }
        }
    }

    for (const Entry& entry : top)
    {
        std::cout << entry.first << std::endl;
    }
    int total = top[0].first * top[1].first * top[2].first;

    return std::to_string(total);
}
