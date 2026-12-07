#include "C1.h"

#include <string>
#include "utils.h"


std::string Day7C1::Solve(const std::vector<std::string>& Input)
{
    std::string shovelCommand = "";
    for (const std::string& line : Input)
    {
        if (line.find("SHOVEL") != std::string::npos)
        {
            shovelCommand = line;
            break;
        }
    }

    Coord result = ParseCommand("SHOVEL", Input);
    return std::to_string(result.X) + "," + std::to_string(result.Y);
}

Coord Day7C1::ParseCommand(const std::string& Command, const std::vector<std::string>& Input)
{
    std::string cmd = "";
    //find the line with this
    for (const std::string& line : Input)
    {
        if (line.starts_with(Command + " is "))
        {
            cmd = line;
			break;
			//Some lines seem to be fake, so we have to try all multiple entries for commands.
        }
    }

	std::string result;
	if (Utils::SubstringAfter(cmd, "between ", result))
	{
		std::vector<std::string> targets = Utils::Split(result, " and ");

		Coord a = ParseCommand(targets[0], Input);
		Coord b = ParseCommand(targets[1], Input);

		return Coord{ (a.X + b.X) / 2, (a.Y + b.Y) / 2 };
	}
	else if (Utils::SubstringAfter(cmd, "from ", result))
	{
		std::string target = Utils::Trim(result);

		Coord targetC = ParseCommand(target, Input);

		Utils::SubstringBetween(cmd, "is ", " from", result);
		std::vector<std::string> c = Utils::Split(result, ',');
		targetC.X += std::stoi(c[0]);
		targetC.Y += std::stoi(c[1]);
		return targetC;
	}
	else if (Utils::SubstringAfter(cmd, "at ", result))
	{
		std::vector<std::string> c = Utils::Split(result, ',');
		return Coord{ std::stoi(c[0]), std::stoi(c[1]) };
	}

    // shouldn't happen.
    return Coord();
}