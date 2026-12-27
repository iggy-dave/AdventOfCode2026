#include "C1.h"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <queue>

std::string Day10C1::Solve(const std::vector<std::string>& Input)
{
    std::uint64_t result = 1;

    for (size_t i = 0; i <= Input.size(); ++i)
    {
        // Split the mazes on blank lines and include the last one
        if (i < Input.size() && !Input[i].empty())
        {
            Grid.push_back(Input[i]);
            continue;
        }

        if (Grid.empty())
            continue;

        result *= MinimumMoves();
        Grid.clear();
    }
    return std::to_string(result);
}

int Day10C1::MinimumMoves()
{
    Shelters.clear();

    // Find the robots and shelters
    std::vector<Coord> robots;
    for (int y = 0; y < Grid.size(); ++y)
    {
        for (int x = 0; x < Grid[y].size(); ++x)
        {
            if (Grid[y][x] == '@')
                robots.push_back({ x, y });
            if (Grid[y][x] == 'S')
                Shelters.push_back({ x, y });
        }
    }

    // Each robot has its own maze so we can just add up the shortest paths
    int moves = 0;
    for (Coord robot : robots)
        moves += FindPath(robot);

    return moves;
}

int Day10C1::EstimateHeuristic(Coord Position) const
{
    // Ignore the walls and count how many steps to the nearest shelter, this can underestimate the moves left but never overestimate them
    int nearest = std::numeric_limits<int>::max();
    for (Coord shelter : Shelters)
    {
        int distance = std::abs(Position.X - shelter.X) + std::abs(Position.Y - shelter.Y);
        nearest = std::min(nearest, distance);
    }
    return nearest;
}

int Day10C1::FindPath(Coord Start) const
{
    constexpr Coord directions[] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

    // Keep track of the fewest moves taken to get to each tile
    std::vector<std::vector<int>> best(Grid.size(), std::vector<int>(Grid[0].size(), -1));
    best[Start.Y][Start.X] = 0;

    std::priority_queue<State> pending;
    pending.push({ Start, 0, EstimateHeuristic(Start) });

    while (!pending.empty())
    {
        // Try the path with the lowest moves so far + estimated moves left
        const State current = pending.top();
        pending.pop();

        const Coord position = current.Position;
        if (current.Moves > best[position.Y][position.X])
            continue;

        // The first shelter we take off the queue is the shortest route
        if (Grid[position.Y][position.X] == 'S')
            return current.Moves;

        for (Coord direction : directions)
        {
            const int x = position.X + direction.X;
            const int y = position.Y + direction.Y;
            if (Grid[y][x] == '#')
                continue;

            // Only revisit a tile if we found a shorter way to get there
            const int moves = current.Moves + 1;
            if (best[y][x] != -1 && best[y][x] <= moves)
                continue;

            best[y][x] = moves;
            pending.push({ { x, y }, moves, EstimateHeuristic({ x, y }) });
        }
    }
    return -1;
}
