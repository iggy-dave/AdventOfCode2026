#include "C2.h"

#include <string>
#include <queue>
#include <iostream>
#include "utils.h"

//basically a jigsaw puzzle. find the any corner and go out from there
std::string Day6C2::Solve(const std::vector<std::string>& Input)
{
	for (const std::string& line : Input)
	{
		ParseLine(line);
	}

	// The light grid is a Large, Square grid. therefore, the cube root of the highest number light is the width/height of the grid.
	GridSize = (int)std::sqrt(LightConnections.size());

	MapGrid();
	Coord answer = ReorientGrid();
	return std::to_string(answer.first) + "," + std::to_string(answer.second);;
}

void Day6C2::ParseLine(const std::string& Line)
{
	static constexpr char delim = '-';
	static constexpr char comma = ',';
	std::vector<std::string> splitLine = Utils::Split(Line, delim);

	if (splitLine.size() < 2)
	{
		return;
	}

	int light = std::stoi(splitLine[0]);

	std::vector<std::string> connections = Utils::Split(splitLine[1], comma);

	std::unordered_set<int>& lightConnectionsRef = LightConnections[light];
	for (std::string& connection : connections)
	{
		//add connections to the main light on this line.
		int lightNumber = std::stoi(connection);
		lightConnectionsRef.insert(lightNumber);

		//add main light to connections
		LightConnections[lightNumber].insert(light);
	}
}

void Day6C2::MapGrid()
{
	int startLight = -1;
	//Find any corner and work towards the middle.
	for (const auto& pair : LightConnections)
	{
		if (pair.second.size() == 2)
		{
			startLight = pair.first;
		}
	}

	//construct a grid
	std::unordered_set<int> plotted;
	LightGrid = std::vector<std::vector<int>>(GridSize, std::vector<int>(GridSize, -1));
	LightGrid[0][0] = startLight;
	plotted.insert(startLight);

	int half = (GridSize / 2) + 1;

	//Move to center of top edge
	for (int y = 0; y < GridSize; ++y)
	{
		for (int x = 0; x < GridSize; ++x)
		{
			//skip first
			if (y == 0 && x == 0)
				continue;

			//Take the left or the up light to map this one from.
			int lastLight = x == 0 ? LightGrid[y - 1][x] : LightGrid[y][x - 1];

			int left = x > 0 ? LightGrid[y][x - 1] : -1;
			int above = y > 0 ? LightGrid[y - 1][x] : -1;
			std::unordered_set<int>& lastConnections = LightConnections[lastLight];
			for (int connection : lastConnections)
			{
				if (plotted.contains(connection))
					continue;

				//Check this connection actually connects to our plotted left/above lights.
				const std::unordered_set<int>& candidateConnections = LightConnections[connection];
				if (x > 0 && !candidateConnections.contains(left))
					continue;

				if (y > 0 && !candidateConnections.contains(above))
					continue;

				//plot corners and edges
				if (x == 0 || x == GridSize - 1 || y == 0 || y == GridSize - 1)
				{
					//a light with 2 connections is a corner or an edge.
					if (candidateConnections.size() != 2 && candidateConnections.size() != 3)
					{
						continue;
					}
				}
				else
				{
					//inner grid
					if (candidateConnections.size() != 4)
					{
						continue;
					}
				}

				//co-ordinate plotted.
				LightGrid[y][x] = connection;
				plotted.insert(connection);
				break;
			}
		}
	}
}

Day6C2::Coord Day6C2::ReorientGrid()
{
	std::unordered_map<int, Coord> localCoordinates;

	for (int y = 0; y < GridSize; ++y)
	{
		for (int x = 0; x < GridSize; ++x)
		{
			localCoordinates[LightGrid[y][x]] = { x, y };
		}
	}

	const Coord required1 = { 47, 30 };
	const Coord required2 = { 29, 59 };
	const Coord required3 = { 56, 35 };

	Coord light1 = localCoordinates[1];
	Coord light2 = localCoordinates[2];
	Coord light3 = localCoordinates[3];

	auto transform = [](Coord point, int orientation) -> Coord
		{
			int x = point.first;
			int y = point.second;

			switch (orientation)
			{
			case 0: return { x,  y };   // unchanged
			case 1: return { -x,  y };   // flip horizontally
			case 2: return { x, -y };   // flip vertically
			case 3: return { -x, -y };   // flip both axes
			case 4: return { y,  x };    // reflect across diagonal
			case 5: return { -y,  x };    // rotate/reflection combination
			case 6: return { y, -x };    // rotate/reflection combination
			case 7: return { -y, -x };    // rotate/reflection combination
			}
		};

	for (int orientation = 0; orientation < 8; ++orientation)
	{
		Coord transformed1 = transform(light1, orientation);

		Coord translation = {
			required1.first - transformed1.first,
			required1.second - transformed1.second
		};

		auto positioned = [&](Coord point) -> Coord
			{
				Coord transformed = transform(point, orientation);

				return {
					transformed.first + translation.first,
					transformed.second + translation.second
				};
			};

		if (positioned(light2) != required2)
		{
			continue;
		}

		if (positioned(light3) != required3)
		{
			continue;
		}

		return positioned(localCoordinates[2026]);
	}
	return {-1,- 1};
}