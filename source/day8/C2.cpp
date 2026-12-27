#include "C2.h"

#include <string>
#include <algorithm>
#include <cmath>
#include "utils.h"

std::string Day8C2::Solve(const std::vector<std::string>& Input)
{
	std::string seed;

	Utils::SubstringAfter(Input[0], "Seed: ", seed);
	std::string temp;
	Utils::SubstringAfter(Input[1], "Password start: ", temp);
	const uint64_t passwordStart = std::stoull(temp) - 1 + 100000000000000;

	Utils::SubstringAfter(Input[2], "Password length: ", temp);
	const uint64_t passwordLength = std::stoull(temp);

	std::string password;
	password.reserve(passwordLength);

	for (uint64_t i = 0; i < passwordLength; ++i)
	{
		password += GetCharacter(seed, passwordStart + i);
	}

	return password;
}

uint64_t Day8C2::GetAppendedCharacterCount(uint64_t N)
{
	return N * (N + 1) / 2;
}

uint64_t Day8C2::FindCursor(uint64_t Index)
{
	uint64_t cursor = 0;

	while (GetAppendedCharacterCount(cursor + 1) <= Index)
	{
		++cursor;
	}

	return cursor;
}

char Day8C2::GetCharacter(const std::string& Seed, uint64_t Index)
{
	if (Seed.size() == 1)
		return Seed[0];

	// Work backwards mapping the character index to its source
	while (Index >= Seed.size())
	{
		const uint64_t relativeIndex = Index - Seed.size();
		const uint64_t cursor = FindCursor(relativeIndex);
		const uint64_t blockStart = Seed.size() + GetAppendedCharacterCount(cursor);
		const uint64_t offset = Index - blockStart;

		// Map the reversed character back to its source.
		Index = cursor * 2 - offset;
	}

	return Seed[Index];
}