#pragma once

#include "../Challenge.h"
#include <unordered_set>
#include <unordered_map>

class Day6C2 final : public Challenge
{
public:
    std::string Solve(const std::vector<std::string>& Input) override;

private:
	using Coord = std::pair<int, int>;

	void ParseLine(const std::string& Line);
	void MapGrid();
	Coord ReorientGrid();

	int GridSize = 0;
	std::unordered_map<int, std::unordered_set<int>> LightConnections;
	std::vector<std::vector<int>> LightGrid;
};
