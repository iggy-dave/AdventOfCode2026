#pragma once

#include "../Challenge.h"

class Day3C2 final : public Challenge
{
public:
    std::string Solve(const std::vector<std::string>& Input) override;

private:
	int FindSquaresFor(const std::vector<std::string>& Input, int X, int Y);
	bool IsInBounds(int X, int Y);
};
