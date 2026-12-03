#include "C2.h"

#include <string>
#include <numbers>
#include <cmath>

typedef std::pair<int, int> Coord;

static int Width = 0;
static int Height = 0;
std::string Day3C2::Solve(const std::vector<std::string>& Input)
{
	Height = (int)Input.size();
	Width = (int)Input[0].size();
	int totalSquares = 0;
	for (int y = 0; y < Height; ++y)
	{
		for (int x = 0; x < Input[y].size(); ++x)
		{
			const char c = Input[y].at(x);
			if (c == '#')
			{
				totalSquares += FindSquaresFor(Input, x, y);
			}
		}
	}

	return std::to_string(totalSquares);
}

int Day3C2::FindSquaresFor(const std::vector<std::string>& Input, int X, int Y)
{
	int foundSquares = 0;
	for (int y = Y; y < Height; ++y)
	{
		for (int x = X + 1; x < Width; ++x)
		{
			// If true, this is the 'top right'
			if (Input[y].at(x) != '#')
			{
				continue;
			}

			const int dx = x - X;
			const int dy = y - Y;

			// Rotate to find the bottom right edge
			const int cx = x - dy;
			const int cy = y + dx;
			// Find the bottom left edge
			const int dxCorner = X - dy;
			const int dyCorner = Y + dx;

			if (IsInBounds(cx, cy) && IsInBounds(dxCorner, dyCorner) &&	Input[cy].at(cx) == '#' && Input[dyCorner].at(dxCorner) == '#')
			{
				++foundSquares;
			}
		}
	}
	return foundSquares;
}

bool Day3C2::IsInBounds(int X, int Y)
{
	return (X >= 0 && X < Width && Y >= 0 && Y < Height);
}
