#pragma once

#include "../Challenge.h"
#include <unordered_set>
#include <unordered_map>

class Day6C1 final : public Challenge
{
public:
    std::string Solve(const std::vector<std::string>& Input) override;

private:
    void ParseLine(const std::string& Line);
    void MapGrid();

    int GridSize = 0;
    std::unordered_map<int, std::unordered_set<int>> LightConnections;
    std::vector<std::vector<int>> LightGrid;
};
