#pragma once

#include <map>
#include "utils.h"
#include "../Challenge.h"

struct LocationEquation
{
	std::map<std::string, double> LocationFactors;
	double X = 0;
	double Y = 0;

	void AddLocation(const std::string& Name, double Factor);
};

class Day7C2 final : public Challenge
{
public:
    std::string Solve(const std::vector<std::string>& Input) override;

private:
	Coord ParseCommand(const std::string& Command, const std::vector<std::string>& Input);
	LocationEquation ParseInstruction(const std::string& Line, const std::string& Command);
};
