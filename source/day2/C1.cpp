#include "C1.h"

#include <string>

static constexpr int WaypointCount = 6;

std::string Day2C1::Solve(const std::vector<std::string>& Input)
{
    int currentWaypoint = 0;
    int distance = 0;

	for (const char c : Input[0])
	{
		const int nextInstructionPosition = GetPosition(c);
		distance += GetDistanceTo(currentWaypoint, nextInstructionPosition);
		currentWaypoint = nextInstructionPosition;
	}

    return std::to_string(distance);
}

int Day2C1::GetPosition(const char Waypoint) const
{
	switch (Waypoint)
	{
	case 'r':
		return 0;
	case 'o':
		return 1;
	case 'y':
		return 2;
	case 'g':
		return 3;
	case 'b':
		return 4;
	case 'v':
		return 5;
	}
	return 0;
}

int Day2C1::GetDistanceTo(int StartPosition, int EndPosition) const
{
	return ((EndPosition - StartPosition + WaypointCount - 1) % WaypointCount) + 1;
}
