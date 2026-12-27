#include "C2.h"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <map>
#include <queue>

std::string Day10C2::Solve(const std::vector<std::string>& Input)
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

int Day10C2::MinimumMoves()
{
    Shelters.clear();
    Distance.assign(Grid.size(), std::vector<int>(Grid[0].size(), -1));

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

    // All the robots get the same instruction, try find one path for the whole group
    return FindGroupPath(robots);
}

int Day10C2::EstimateHeuristic(Coord Position) const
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

int Day10C2::FindPath(Coord Start) const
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

int Day10C2::EstimateGroupHeuristic(const std::vector<Coord>& Robots)
{
    int remaining = 0;
    for (Coord robot : Robots)
    {
        // The walls never change so we only need to find the shortest path once per tile
        int& moves = Distance[robot.Y][robot.X];
        if (moves == -1)
            moves = FindPath(robot);

        // One broadcast can move every robot so use the longest path as a lower bound
        remaining = std::max(remaining, moves);
    }
    return remaining;
}

int Day10C2::FindGroupPath(const std::vector<Coord>& Start)
{
    constexpr Coord directions[] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

    // Keep track of the fewest moves taken to get all the robots into the same set of positions
    std::map<std::vector<Coord>, int> best;
    best[Start] = 0;

    std::priority_queue<GroupState> pending;
    pending.push({ Start, 0, EstimateGroupHeuristic(Start) });

    while (!pending.empty())
    {
        // Try the path with the lowest moves so far + estimated moves left
        const GroupState current = pending.top();
        pending.pop();

        if (current.Moves > best[current.Robots])
            continue;

        // If the furthest robot is 0 moves away then they're all in shelters
        if (current.Remaining == 0)
            return current.Moves;

        for (Coord direction : directions)
        {
            // Move every robot that can move, even if it's already in a shelter
            std::vector<Coord> robots = current.Robots;
            for (Coord& robot : robots)
            {
                const int x = robot.X + direction.X;
                const int y = robot.Y + direction.Y;
                if (Grid[y][x] != '#')
                    robot = { x, y };
            }

            // Only revisit these positions if we found a shorter way to get here
            const int moves = current.Moves + 1;
            auto found = best.find(robots);
            if (found != best.end() && found->second <= moves)
                continue;

            best[robots] = moves;
            pending.push({ robots, moves, EstimateGroupHeuristic(robots) });
        }
    }
    return -1;
}
