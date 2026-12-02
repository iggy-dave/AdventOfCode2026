#include "C2.h"

#include <string>
#include <algorithm>

static constexpr int WaypointCount = 6;

std::string Day2C2::Solve(const std::vector<std::string>& Input)
{
	int currentWaypoint = 0;
	int distance = 0;

	std::string line = Input[0];
	std::sort(line.begin(), line.end(), [this](char a, char b)
	{
		//start at red, but then reverse order
		const int aPos = GetPosition(a);
		const int bPos = GetPosition(b);

		if(aPos == 0)
			return bPos != 0;

		if(bPos == 0)
			return false;

		return aPos > bPos;
	});

	for (const char c : line)
	{
		const int nextInstructionPosition = GetPosition(c);
		distance += GetDistanceTo(currentWaypoint, nextInstructionPosition);
		currentWaypoint = nextInstructionPosition;
	}

	return std::to_string(distance);
}

int Day2C2::GetPosition(const char Waypoint) const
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

int Day2C2::GetDistanceTo(int StartPosition, int EndPosition) const
{
	return ((EndPosition - StartPosition + WaypointCount - 1) % WaypointCount) + 1;
}
