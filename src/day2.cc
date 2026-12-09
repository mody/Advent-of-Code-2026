#include <fmt/core.h>

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <map>
#include <string>
#include <vector>

static const std::array WAYPOINTS = {'r', 'o', 'y', 'g', 'b', 'v'};

unsigned distance(unsigned from, char dst)
{
    const unsigned to = std::ranges::distance(WAYPOINTS.begin(), std::ranges::find(WAYPOINTS, dst));
    if (from < to) {
        return to - from;
    } else {
        return to + WAYPOINTS.size() - from;
    }
}

void part1(std::string const& route)
{
    uint64_t length{0};
    unsigned pos{0};

    for (auto const& c : route) {
        do {
            ++length;
            pos = (pos + 1) % WAYPOINTS.size();
        } while(WAYPOINTS.at(pos) != c);
    }

    fmt::println("1: {}", length);
}


void part2(std::string const& route)
{
    uint64_t length{0};
    unsigned pos{0};

    std::map<char, unsigned> counts;
    for (auto const& c : route) {
        ++counts.emplace(c, 0).first->second;
    }

    for(;;) {
        unsigned max_dist{0};
        char next_move;

        for (auto const& [key, val] : counts) {
            auto const dist{distance(pos, key)};
            if (val && dist > max_dist) {
                max_dist = dist;
                next_move = key;
            }
        }

        if (max_dist == 0) {
            break;
        }

        --counts.at(next_move);

        length += max_dist;
        pos = (pos + max_dist) % WAYPOINTS.size();
    }

    fmt::println("2: {}", length);
}


int main()
{
    std::vector<std::string> routes;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            break;
        }
        routes.emplace_back(std::move(line));
    }

    for (auto const& route : routes) {
        part1(route);
        part2(route);
    }

    return 0;
}
