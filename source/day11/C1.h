#pragma once

#include "../Challenge.h"

class Day11C1 final : public Challenge
{
public:
    std::string Solve(const std::vector<std::string>& Input) override;

private:
    bool Condition(const std::string& ConditionString);
    int64_t ParseInstruction(const std::string& Line);
    int64_t ParseValue(const std::string& String);

    int64_t Register = 2026;
};
