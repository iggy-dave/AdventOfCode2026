#pragma once

#include "../Challenge.h"
#include <functional>


class Day5C1 final : public Challenge
{
	using Number = uint64_t;
	using ButtonFunc = std::function<Number(Number)>;

public:
    std::string Solve(const std::vector<std::string>& Input) override;

private:
	ButtonFunc ParseButton(const std::string& input);
	Number ParseInstructions(const std::vector<ButtonFunc>& buttons);
};
