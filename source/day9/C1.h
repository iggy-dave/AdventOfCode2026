#pragma once

#include "../Challenge.h"

class Day9C1 final : public Challenge
{
public:
    std::string Solve(const std::vector<std::string>& Input) override;

private:
    bool UpdateNode(std::vector<std::vector<char>>& Grid, int X, int Y);
	bool IsInBounds(int X, int Y) const;
	bool CanConnectDirection(struct Coord Direction, char Char) const;
	std::size_t CalculatePrintTime(const std::vector<std::vector<char>>& Grid) const;
	int Height = 0;
	int Width = 0;
};
