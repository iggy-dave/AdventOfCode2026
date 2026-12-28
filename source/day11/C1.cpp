#include "C1.h"

#include <string>
#include "utils.h"

std::string Day11C1::Solve(const std::vector<std::string>& Input)
{
    for (const std::string& line : Input)
    {
        Register = ParseInstruction(line);
    }

    return std::to_string(Register);
}

int64_t Day11C1::ParseInstruction(const std::string& Line)
{
    std::string instruction;
    if (Utils::SubstringAfter(Line, " = ", instruction))
    {
        std::string condition;
        if (Utils::SubstringAfter(Line, " if ", condition)) {
            if (!Condition(condition))
            {
                return Register;
            }

            //Trim condition out.
            Utils::SubstringBefore(instruction, " if ", instruction);
        }

        if (Utils::StringContains(instruction, " + ")) 
        {
            std::vector<std::string> values = Utils::Split(instruction, " + ");
            int64_t left = ParseValue(values[0]);
            int64_t right = ParseValue(values[1]);

            return left + right;
        }
        else if (Utils::StringContains(instruction, " - "))
        {
			std::vector<std::string> values = Utils::Split(instruction, " - ");
			int64_t left = ParseValue(values[0]);
			int64_t right = ParseValue(values[1]);

			return left - right;
        }
    }

    return Register;
}

int64_t Day11C1::ParseValue(const std::string& String)
{
    std::string str = Utils::Trim(String);
    if (str == "acc")
    {
        return Register;
    }
    return std::stoll(str);
}

bool Day11C1::Condition(const std::string& ConditionString)
{
    //parse conditions.
    std::string checkValStr;
    if (Utils::StringContains(ConditionString, '<'))
    {
        Utils::SubstringAfter(ConditionString, " < ", checkValStr);
        int64_t checkVal = std::stoll(checkValStr);

        return Register < checkVal;
    }
    else if (Utils::StringContains(ConditionString, '>'))
    {
		Utils::SubstringAfter(ConditionString, " > ", checkValStr);
		int64_t checkVal = std::stoll(checkValStr);

		return Register > checkVal;
    }
    return false;
}