#pragma once

#include "../Challenge.h"

class Day8C2 final : public Challenge
{
public:
    std::string Solve(const std::vector<std::string>& Input) override;

private:
    char GetCharacter(const std::string& Seed, uint64_t Index);
	uint64_t GetAppendedCharacterCount(uint64_t N);
	uint64_t FindCursor(uint64_t Index);
};
