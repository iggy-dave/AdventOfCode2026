#pragma once

#include "../Challenge.h"

class Day4C2 final : public Challenge
{
public:
    std::string Solve(const std::vector<std::string>& Input) override;

private:
    int GetMinimumInstructions(const std::string& barcode);
};
