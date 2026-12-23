#include "point2d.h"

#include <fmt/core.h>
#include <fmt/ranges.h>

#include <boost/regex.hpp>

#include <cassert>
#include <iostream>
#include <string>
#include <unordered_map>

using Coord = int64_t;
using Point = Gfx_2d::Point<Coord>;

using Map = std::unordered_map<std::string, Point>;

void part1(std::vector<std::string> input)
{
    static const boost::regex RX1("([A-Z]+) is at (\\d+),(\\d+)");
    static const boost::regex RX2("([A-Z]+) is ([+-]\\d+),([+-]\\d+) from ([A-Z]+)");
    static const boost::regex RX3("([A-Z]+) is between ([A-Z]+) and ([A-Z]+)");

    Map world;

    for (; !input.empty();) {
        std::vector<std::string> output;

        for (auto const& line : input) {
            boost::smatch m;
            if (boost::regex_match(line, m, RX1)) {
                Point px;
                px.x = std::stoll(m.str(2));
                px.y = std::stoll(m.str(3));
                world.emplace(m.str(1), std::move(px));
            }
            else if (boost::regex_match(line, m, RX2)) {
                auto src{m.str(4)};
                if (!world.contains(src)) {
                    output.emplace_back(line);
                    continue;
                }
                Point px{world.at(src)};
                px.x += std::stoll(m.str(2));
                px.y += std::stoll(m.str(3));
                world.emplace(m.str(1), std::move(px));
            }
            else if (boost::regex_match(line, m, RX3)) {
                auto src1{m.str(2)};
                auto src2{m.str(3)};
                if (!world.contains(src1) || !world.contains(src2)) {
                    output.emplace_back(line);
                    continue;
                }
                auto px1{world.at(src1)};
                auto px2{world.at(src2)};
                auto diff{px2-px1};
                diff.dx /= 2;
                diff.dy /= 2;
                world.emplace(m.str(1), px1 + diff);
            }

            if (world.contains("SHOVEL")) {
                break;
            }
        }

        if (world.contains("SHOVEL")) {
            break;
        }

        std::swap(input, output);
    }

    fmt::println("1: {},{}", world.at("SHOVEL").x, world.at("SHOVEL").y);
}


int main()
{
    std::vector<std::string> input;

    std::string line;
    while(std::getline(std::cin, line)) {
        if (line.empty()) {
            break;
        }
        input.emplace_back(std::move(line));
    }

    part1(input);

    return 0;
}
