#pragma once

#include "../Challenge.h"

struct Coord;

class Day7C1 final : public Challenge
{
public:
    std::string Solve(const std::vector<std::string>& Input) override;

private:
    Coord ParseCommand(const std::string& Command, const std::vector<std::string>& Input);

    
};
