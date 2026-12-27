#include "C2.h"

#include <string>
#include <vector>
#include "utils.h"

constexpr Coord Directions[] = {
		{-1, 0}, {1, 0}, {0, -1}, {0, 1}
};
constexpr char Shapes[] = { '|', '-', 'F', '7', 'L', 'J' };

std::string Day9C2::Solve(const std::vector<std::string>& Input)
{
	Height = (int)Input.size();
	Width = (int)Input[0].length();
	std::vector<std::vector<char>> grid(Height, std::vector<char>(Width, '.'));

	//fill grid
	for (int y = 0; y < Height; ++y)
	{
		for (int x = 0; x < Width; ++x)
		{
			grid[y][x] = Input[y].at(x);
		}
	}


	//rebuild grid until no more changes
	bool changed = true;
	while (changed)
	{
		changed = false;

		for (int y = 0; y < Height; ++y)
		{
			for (int x = 0; x < Width; ++x)
			{
				if (UpdateNode(grid, x, y))
				{
					changed = true;
				}
			}
		}
	}

	RepairCircuit(grid);
	size_t printTime = CalculatePrintTime(grid);
	return std::to_string(printTime);
}

bool Day9C2::IsInBounds(int X, int Y) const
{
	return X >= 0 && X < Width && Y >= 0 && Y < Height;
}

bool Day9C2::CanConnectDirection(Coord Direction, char Char) const
{
	if (Direction.X == -1) // Neighbour is on the left and must open right.
		return Char == '-' || Char == 'F' || Char == 'L';

	if (Direction.X == 1) // Neighbour is on the right and must open left.
		return Char == '-' || Char == '7' || Char == 'J';

	if (Direction.Y == -1) // Neighbour is above and must open down.
		return Char == '|' || Char == 'F' || Char == '7';

	if (Direction.Y == 1) // Neighbour is below and must open up.
		return Char == '|' || Char == 'L' || Char == 'J';

	return false;
}

bool Day9C2::UpdateNode(std::vector<std::vector<char>>& Grid, int X, int Y)
{
	if (Grid[Y][X] != '.')
		return false;
	
	char onlyMatchingShape = '.';

	for (char shape : Shapes)
	{
		bool matches = true;

		for (const Coord& direction : Directions)
		{
			const int neighbourX = X + direction.X;
			const int neighbourY = Y + direction.Y;
			const char neighbour = IsInBounds(neighbourX, neighbourY) ? Grid[neighbourY][neighbourX] : '#';

			if (neighbour == '.')
				continue;

			const bool neighbourOpensTowardUs = CanConnectDirection(direction, neighbour);

			const Coord reverseDirection{ -direction.X, -direction.Y };
			const bool shapeOpensTowardNeighbour = CanConnectDirection(reverseDirection, shape);

			if (neighbourOpensTowardUs != shapeOpensTowardNeighbour)
			{
				matches = false;
				break;
			}
		}

		if (!matches)
			continue;

		if (onlyMatchingShape != '.')
			return false;

		onlyMatchingShape = shape;
	}

	if (onlyMatchingShape == '.')
		return false;

	Grid[Y][X] = onlyMatchingShape;
	return true;
}

std::size_t Day9C2::CalculatePrintTime(const std::vector<std::vector<char>>& Grid) const
{
	std::size_t totalPrintTime = 0;

	for (std::size_t y = 0; y < Grid.size(); ++y)
	{
		for (std::size_t x = 0; x < Grid[y].size(); ++x)
		{
			int basePrintTime;
			switch (Grid[y][x])
			{
			case '|': basePrintTime = 2;  break;
			case '-': basePrintTime = 3;  break;
			case 'F': basePrintTime = 5;  break;
			case '7': basePrintTime = 7;  break;
			case 'L': basePrintTime = 11; break;
			case 'J': basePrintTime = 13; break;
			default: continue; // Skip '#' and unresolved '.' tiles.
			}

			const std::size_t positionFactor = 1 + y + 1000 * x;
			totalPrintTime += basePrintTime * positionFactor;
		}
	}

	return totalPrintTime;
}

bool Day9C2::RepairCircuit(std::vector<std::vector<char>>& Grid) const
{
	const auto fits = [&](int x, int y, char shape)
		{
			for (const Coord& direction : Directions)
			{
				const int nx = x + direction.X;
				const int ny = y + direction.Y;
				const char neighbour = IsInBounds(nx, ny) ? Grid[ny][nx] : '#';

				if (neighbour == '.')
					continue;

				const Coord reverse{ -direction.X, -direction.Y };
				if (CanConnectDirection(reverse, shape) != CanConnectDirection(direction, neighbour))
				{
					return false;
				}
			}

			return true;
		};

	Coord bestTile{ -1, -1 };
	std::string bestShapes;
	bool changed = true;

	while(changed)
	{
		changed = false;
		bestShapes.clear();

		for (int y = 0; y < Height; ++y)
		{
			for (int x = 0; x < Width; ++x)
			{
				const char tile = Grid[y][x];
				if (tile == '#')
					continue;

				if (tile != '.')
				{
					if (!fits(x, y, tile))
						return false;

					continue;
				}

				std::string candidates;
				for (char shape : Shapes)
				{
					if (fits(x, y, shape))
						candidates += shape;
				}

				if (candidates.empty())
					return false;

				if (candidates.size() == 1)
				{
					Grid[y][x] = candidates.front();
					changed = true;
				}
				else if (bestShapes.empty() || candidates.size() < bestShapes.size())
				{
					bestTile = Coord{ x, y };
					bestShapes = candidates;
				}
			}
		}
	};

	if (!CanFormOneCircuit(Grid))
		return false;

	if (bestShapes.empty())
		return true; // Every trace has two matching ends and is reachable.

	for (char shape : bestShapes)
	{
		auto trial = Grid;
		trial[bestTile.Y][bestTile.X] = shape;

		if (RepairCircuit(trial))
		{
			Grid.swap(trial);
			return true;
		}
	}

	return false;
}

bool Day9C2::CanFormOneCircuit(const std::vector<std::vector<char>>& Grid) const
{
	Coord start{ -1, -1 };
	std::size_t traceCount = 0;

	for (int y = 0; y < Height; ++y)
	{
		for (int x = 0; x < Width; ++x)
		{
			if (Grid[y][x] == '#')
				continue;

			if (traceCount == 0)
				start = Coord{ x, y };

			++traceCount;
		}
	}

	if (traceCount == 0)
		return false;

	std::vector<std::vector<bool>> visited(Height, std::vector<bool>(Width, false));
	std::vector<Coord> reachable{ start };
	visited[start.Y][start.X] = true;

	for (std::size_t i = 0; i < reachable.size(); ++i)
	{
		const Coord tile = reachable[i];
		const char shape = Grid[tile.Y][tile.X];

		for (const Coord& direction : Directions)
		{
			const int x = tile.X + direction.X;
			const int y = tile.Y + direction.Y;

			if (!IsInBounds(x, y) || visited[y][x] || Grid[y][x] == '#')
				continue;

			const Coord reverse{ -direction.X, -direction.Y };
			if (shape != '.' && !CanConnectDirection(reverse, shape))
				continue;

			const char neighbour = Grid[y][x];
			if (neighbour != '.' &&
				!CanConnectDirection(direction, neighbour))
			{
				continue;
			}

			visited[y][x] = true;
			reachable.push_back(Coord{ x, y });
		}
	}

	return reachable.size() == traceCount;
}