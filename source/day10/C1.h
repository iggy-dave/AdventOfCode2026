#pragma once

#include "../Challenge.h"
#include "../utils.h"

class Day10C1 final : public Challenge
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

    std::vector<std::string> Grid;
    std::vector<Coord> Shelters;

    int MinimumMoves();
    int FindPath(Coord Start) const;
    int EstimateHeuristic(Coord Position) const;
};
