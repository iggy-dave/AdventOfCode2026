#include "C1.h"

#include <string>
#include <algorithm>
#include "utils.h"

std::string Day8C1::Solve(const std::vector<std::string>& Input)
{
    std::string seed;
    
    Utils::SubstringAfter(Input[0], "Seed: ", seed);
    std::string temp;
    Utils::SubstringAfter(Input[1], "Password start: ", temp);
    int passwordStart = std::stoi(temp) - 1;

    Utils::SubstringAfter(Input[2], "Password length: ", temp);
    int passwordLength = std::stoi(temp);

    std::string passwordPass = seed;
    int passLengthRequired = passwordStart + passwordLength;
    int cursor = 0;
    while (passwordPass.length() < passLengthRequired)
    {
        std::string str = passwordPass.substr(cursor, cursor +1);
        std::reverse(str.begin(), str.end());
        passwordPass += str;
        cursor++;
    }

    std::string password = passwordPass.substr(passwordStart, passwordLength);

    return password;
}
