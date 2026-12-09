#include <fmt/core.h>

#include <array>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// roygbv

void part1(std::string const& route)
{
    uint64_t length{0};

    std::array waypoints = {'r', 'o', 'y', 'g', 'b', 'v'};
    unsigned pos{0};

    for (auto const& c : route) {
        do {
            ++length;
            pos = (pos + 1) % waypoints.size();
        } while(waypoints.at(pos) != c);
    }

    fmt::println("1: {}", length);
}

int main()
{
    std::vector<std::string> routes;

    std::string line;
    while(std::getline(std::cin, line)) {
        if (line.empty()) {
            break;
        }
        routes.emplace_back(std::move(line));
    }

    for (auto const& route : routes) {
        part1(route);
    }

    return 0;
}
