#pragma once

#include <string>
#include <vector>

struct Coord
{
	int X = 0;
	int Y = 0;

	std::string ToString() const
	{
		return std::to_string(X) + "," + std::to_string(Y);
	}

	bool operator<(const Coord& Other) const
	{
		if (X != Other.X)
			return X < Other.X;

		return Y < Other.Y;
	}
};

class Utils
{
public:
    static std::vector<std::string> ReadLines(const std::string& FilePath);
    static std::string Trim(const std::string& Value);
    static bool SubstringBetween(const std::string& Value, const std::string& StartSubstring, const std::string& EndSubstring, std::string& Result);
    static bool SubstringBefore(const std::string& Value, const std::string& Substring, std::string& Result);
    static bool SubstringAfter(const std::string& Value, const std::string& Substring, std::string& Result);
	static bool StringContains(const std::string& Value, const std::string& Substring);
	static bool StringContains(const std::string& Value, const char Delim);
    static std::vector<std::string> Split(const std::string& Value, char Delimiter);
    static std::vector<std::string> Split(const std::string& Value, const std::string& Delimiter);
    static bool IsInteger(const std::string& Value);
};
