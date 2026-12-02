#pragma once

#include "../Challenge.h"

class Day2C1 final : public Challenge
{
public:
    std::string Solve(const std::vector<std::string>& Input) override;

private:
    int GetPosition(const char Waypoint) const;
    int GetDistanceTo(int StartPosition, int EndPosition) const;
};
