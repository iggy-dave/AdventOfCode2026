#include "C2.h"

#include <cmath>
#include <iterator>
#include <utility>

std::string Day7C2::Solve(const std::vector<std::string>& Input)
{
	Coord result = ParseCommand("X", Input);
	return result.ToString();
}

Coord Day7C2::ParseCommand(const std::string& Command, const std::vector<std::string>& Input)
{
	std::map<std::string, LocationEquation> equations;

	for (const std::string& line : Input)
	{
		if (Utils::Trim(line).empty())
			continue;

		LocationEquation equation = ParseInstruction(line, Command);
		while (!equation.LocationFactors.empty())
		{
			const auto [name, coefficient] = *equation.LocationFactors.rbegin();
			if (name.empty())
			{
				return Coord{
					static_cast<int>(std::lround(equation.X / coefficient)),
					static_cast<int>(std::lround(equation.Y / coefficient))
				};
			}

			const auto previous = equations.find(name);
			if (previous == equations.end())
			{
				equations.emplace(name, std::move(equation));
				break;
			}

			const LocationEquation& other = previous->second;
			const double factor = coefficient / other.LocationFactors.rbegin()->second;
			equation.LocationFactors.erase(name);
			for (auto term = std::next(other.LocationFactors.rbegin()); term != other.LocationFactors.rend(); ++term)
			{
				equation.AddLocation(term->first, -factor * term->second);
			}
			equation.X -= factor * other.X;
			equation.Y -= factor * other.Y;
		}
	}

	return Coord();
}

void LocationEquation::AddLocation(const std::string& Name, double Factor)
{
	double& coefficient = LocationFactors[Name];
	coefficient += Factor;

	static constexpr double Tolerance = 0.000000001;
	if (std::abs(coefficient) < Tolerance)
		LocationFactors.erase(Name);
}

LocationEquation Day7C2::ParseInstruction(const std::string& Line, const std::string& Command)
{
	LocationEquation equation;
	std::string name;
	std::string result;
	Utils::SubstringBefore(Line, " is ", name);

	// Sort the requested location first so it is eliminated last.
	const auto key = [&Command](const std::string& Name)
	{
		return Name == Command ? std::string() : Name;
	};

	if (Utils::SubstringAfter(Line, "between ", result))
	{
		std::vector<std::string> targets = Utils::Split(result, " and ");
		equation.AddLocation(key(name), 2);
		equation.AddLocation(key(targets[0]), -1);
		equation.AddLocation(key(Utils::Trim(targets[1])), -1);
	}
	else
	{
		equation.AddLocation(key(name), 1);
		if (Utils::SubstringAfter(Line, "from ", result))
		{
			equation.AddLocation(key(Utils::Trim(result)), -1);
			Utils::SubstringBetween(Line, "is ", " from", result);
		}
		else
		{
			Utils::SubstringAfter(Line, "at ", result);
		}

		std::vector<std::string> c = Utils::Split(result, ',');
		const Coord coords{ std::stoi(c[0]), std::stoi(c[1]) };
		equation.X = coords.X;
		equation.Y = coords.Y;
	}

	return equation;
}
