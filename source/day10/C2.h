#pragma once

#include "../Challenge.h"
#include "../utils.h"

class Day10C2 final : public Challenge
{
public:
    std::string Solve(const std::vector<std::string>& Input) override;

private:
    struct State
    {
        Coord Position;
        int Moves;
        int Remaining;

        bool operator<(const State& Other) const
        {
            //priority_queue puts the largest first so reverse the comparison
            return Moves + Remaining > Other.Moves + Other.Remaining;
        }
    };

    struct GroupState
    {
        std::vector<Coord> Robots;
        int Moves;
        int Remaining;

        bool operator<(const GroupState& Other) const
        {
            //priority_queue puts the largest first so reverse the comparison
            return Moves + Remaining > Other.Moves + Other.Remaining;
        }
    };

    std::vector<std::string> Grid;
    std::vector<Coord> Shelters;
    std::vector<std::vector<int>> Distance;

    int MinimumMoves();
    int FindGroupPath(const std::vector<Coord>& Start);
    int FindPath(Coord Start) const;
    int EstimateHeuristic(Coord Position) const;
    int EstimateGroupHeuristic(const std::vector<Coord>& Robots);
};
