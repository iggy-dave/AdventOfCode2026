#include "C1.h"

#include <string>

std::string Day3C1::Solve(const std::vector<std::string>& Input)
{
    int totalSquares = 0;
    for (int y = 0; y < Input.size(); ++y)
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

int Day3C1::FindSquaresFor(const std::vector<std::string>& Input, int X, int Y)
{
    int foundSquares = 0;
    const int totalLines = (int)Input.size();

    const std::string& line = Input[Y];
    const int lineSize = (int)line.size();

    for (int x = X + 1; x < lineSize; ++x)
    {
        const char c = line.at(x);
        if (c == '#')
        {
            //check bottom left and right for squares
            const int length = x - X;

            if (Y + length >= totalLines || X + length > lineSize)
            {
                //Square would be out of bounds.
                continue;
            }

            const int bottomY = Y + length;
            const char bl = Input[bottomY].at(X);
            const char br = Input[bottomY].at(x);
            if (bl == '#' && br == '#')
            {
                foundSquares++;
            }
        }
    }
    return foundSquares;
}
