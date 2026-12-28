#include "utils.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>

std::vector<std::string> Utils::ReadLines(const std::string& FilePath)
{
    std::ifstream input(FilePath);
    if (!input)
    {
        throw std::runtime_error("Unable to open input file: " + FilePath);
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(input, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        lines.push_back(line);
    }
    return lines;
}

std::string Utils::Trim(const std::string& Value)
{
    const auto first = std::find_if_not(Value.begin(), Value.end(),
        [](unsigned char Character) { return std::isspace(Character) != 0; });
    const auto last = std::find_if_not(Value.rbegin(), Value.rend(),
        [](unsigned char Character) { return std::isspace(Character) != 0; }).base();

    if (first >= last)
    {
        return {};
    }
    return { first, last };
}

bool Utils::SubstringBetween(const std::string& Value, const std::string& StartSubstring, const std::string& EndSubstring, std::string& Result)
{
	size_t start = Value.find(StartSubstring);

	if (start == std::string::npos)
	{
		return false;
	}

	start += StartSubstring.length();

	const size_t end = Value.find(EndSubstring, start);
	if (end == std::string::npos)
	{
		return false;
	}

	Result = Value.substr(start, end - start);
	return true;
}

bool Utils::SubstringBefore(const std::string& Value, const std::string& Substring, std::string& Result)
{
	const size_t pos = Value.find(Substring);

	if (pos == std::string::npos)
	{
		return false;
	}

	Result = Value.substr(0, pos);
	return true;
}

bool Utils::SubstringAfter(const std::string& Value, const std::string& Substring, std::string& Result)
{
	const size_t pos = Value.find(Substring);

	if (pos == std::string::npos)
	{
		return false;
	}

	Result = Value.substr(pos + Substring.length());
	return true;
}

bool Utils::StringContains(const std::string& Value, const char Delim)
{
	const size_t pos = Value.find(Delim);
	return pos != std::string::npos;
}

bool Utils::StringContains(const std::string& Value, const std::string& Substring)
{
	const size_t pos = Value.find(Substring);
	return pos != std::string::npos;
}

std::vector<std::string> Utils::Split(const std::string& Value, char Delimiter)
{
    std::vector<std::string> parts;
    std::string part;
    for (const char character : Value)
    {
        if (character == Delimiter)
        {
            parts.push_back(part);
            part.clear();
        }
        else
        {
            part += character;
        }
    }
    parts.push_back(part);
    return parts;
}

std::vector<std::string> Utils::Split(const std::string& Value, const std::string& Delimiter)
{
	if (Delimiter.empty())
	{
		return { Value };
	}

	std::vector<std::string> parts;

	size_t start = 0;
	size_t end = 0;

	while ((end = Value.find(Delimiter, start)) != std::string::npos)
	{
		parts.push_back(Value.substr(start, end - start));
		start = end + Delimiter.length();
	}

	parts.push_back(Value.substr(start));

	return parts;
}

bool Utils::IsInteger(const std::string& Value)
{
    if (Value.empty())
    {
        return false;
    }

    const std::size_t start = Value.front() == '-' || Value.front() == '+' ? 1 : 0;
    return start < Value.size() && std::all_of(Value.begin() + static_cast<std::ptrdiff_t>(start), Value.end(),
        [](unsigned char Character) { return std::isdigit(Character) != 0; });
}
