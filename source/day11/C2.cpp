#include "C2.h"

#include <algorithm>
#include <limits>

#include "utils.h"

std::string Day11C2::Solve(const std::vector<std::string>& Input)
{
    std::vector<Range> ranges = { { 2026, 2026 } };

    for (int i = static_cast<int>(Input.size()) - 1; i >= 0; --i)
    {
        ranges = ReverseInstruction(Input[i], ranges);
        MergeRanges(ranges);
    }

    int64_t result = 0;
    for (const Range& range : ranges)
    {
        result += range.High - range.Low + 1;
    }

    return std::to_string(result);
}

std::vector<Day11C2::Range> Day11C2::ReverseInstruction(const std::string& Command, const std::vector<Range>& Ranges)
{
    std::string instruction;
    if (!Utils::SubstringAfter(Command, " = ", instruction))
    {
        return {};
    }

    std::string condition;
    const bool hasCondition = Utils::SubstringAfter(instruction, " if ", condition);
    bool lessThan = false;
    int64_t limit = 0;
    if (hasCondition)
    {
        Utils::SubstringBefore(instruction, " if ", instruction);

        std::string threshold;
        lessThan = Utils::SubstringAfter(condition, " < ", threshold);
        if (!lessThan)
        {
            Utils::SubstringAfter(condition, " > ", threshold);
        }
        limit = ParseValue(threshold);
    }

    const bool isAddition = Utils::StringContains(instruction, " + ");
    const auto values = Utils::Split(instruction, isAddition ? " + " : " - ");
    const bool accOnLeft = IsAcc(values[0]);

    int64_t number;
    if (accOnLeft)
    {
        number = ParseValue(values[1]);
    }
    else
    {
        number = ParseValue(values[0]);
    }

    std::vector<Range> result;
    for (const Range& after : Ranges)
    {
        Range before = after;
        if (isAddition)
        {
            before.Low -= number;
            before.High -= number;
        }
        else
        {
            if (accOnLeft)
            {
                before.Low += number;
                before.High += number;
            }
            else
            {
                // X - acc reverses the endpoints.
                before.Low = number - after.High;
                before.High = number - after.Low;
            }
        }

        if (!hasCondition)
        {
            result.push_back(before);
            continue;
        }

        // A skipped instruction leaves the accumulator where it was.
        Range skipped = after;
        if (lessThan)
        {
            skipped.Low = std::max(skipped.Low, limit);
            if (before.Low < limit)
            {
                before.High = std::min(before.High, limit - 1);
                result.push_back(before);
            }
        }
        else
        {
            skipped.High = std::min(skipped.High, limit);
            if (before.High > limit)
            {
                before.Low = std::max(before.Low, limit + 1);
                result.push_back(before);
            }
        }

        if (skipped.Low <= skipped.High)
        {
            result.push_back(skipped);
        }
    }

    return result;
}

void Day11C2::MergeRanges(std::vector<Range>& Ranges)
{
    std::sort(Ranges.begin(), Ranges.end(), [](const Range& Left, const Range& Right)
    {
        return Left.Low < Right.Low;
    });

    std::vector<Range> merged;
    for (const Range& range : Ranges)
    {
        if (merged.empty())
        {
            merged.push_back(range);
            continue;
        }

        Range& last = merged.back();
        if (last.High == std::numeric_limits<int64_t>::max() || range.Low <= last.High + 1)
        {
            last.High = std::max(last.High, range.High);
        }
        else
        {
            merged.push_back(range);
        }
    }

    Ranges.swap(merged);
}

bool Day11C2::IsAcc(const std::string& String)
{
    return Utils::Trim(String) == "acc";
}

int64_t Day11C2::ParseValue(const std::string& String)
{
    std::string str = Utils::Trim(String);
    return std::stoll(str);
}
