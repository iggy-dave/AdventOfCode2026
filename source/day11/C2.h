#pragma once

#include "../Challenge.h"
#include <cstdint>
#include <vector>

class Day11C2 final : public Challenge
{
public:
    std::string Solve(const std::vector<std::string>& Input) override;

private:
    struct Range
    {
        int64_t Low;
        int64_t High;
    };

    std::vector<Range> ReverseInstruction(const std::string& Command, const std::vector<Range>& Ranges);
    void MergeRanges(std::vector<Range>& Ranges);
    int64_t ParseValue(const std::string& String);
    bool IsAcc(const std::string& String);
};
