#include "C1.h"

#include <string>
#include <queue>
#include <iostream>
#include "utils.h"

//basically a jigsaw puzzle. find the any corner and go out from there
std::string Day6C1::Solve(const std::vector<std::string>& Input)
{
    for (const std::string& line : Input)
    {
        ParseLine(line);
    }

	// The light grid is a Large, Square grid. therefore, the cube root of the highest number light is the width/height of the grid.
	GridSize = (int)std::sqrt(LightConnections.size());

    MapGrid();

    for (int y = 0; y < GridSize; ++y)
    {
        for (int x = 0; x < GridSize; ++x)
        {
            std::cout << std::to_string(LightGrid[x][y]) << "   ";
        }
        std::cout << std::endl;
    }

	int half = (GridSize / 2);
    return std::to_string(LightGrid[half][half]);
}

void Day6C1::ParseLine(const std::string& Line)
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

void Day6C1::MapGrid()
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
    for(int y = 0; y < GridSize; ++y)
    {
        for (int x = 0; x < GridSize; ++x)
        {   
            //skip first
            if(y == 0 && x == 0)
                continue;

            //Take the left or the up light to map this one from.
            int lastLight = x == 0 ? LightGrid[y-1][x] : LightGrid[y][x-1];
            
            int left = x > 0 ? LightGrid[y][x-1] : -1;
            int above = y > 0 ? LightGrid[y-1][x] : -1;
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
                if(x == 0 || x == GridSize - 1 || y == 0 || y == GridSize - 1)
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
