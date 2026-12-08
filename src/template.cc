#include <fmt/core.h>

#include <cassert>
#include <iostream>
#include <string>

int main()
{
    std::string line;
    while(std::getline(std::cin, line)) {
        if (line.empty()) {
            break;
        }
    }

    return 0;
}
