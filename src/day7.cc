#include "point2d.h"

#include <fmt/core.h>
#include <fmt/ranges.h>

#include <boost/regex.hpp>

#include <cassert>
#include <deque>
#include <iostream>
#include <string>
#include <unordered_map>
#include <variant>

// helper type for the visitor #4
template<class... Ts>
struct overloaded : Ts...
{
    using Ts::operator()...;
};
// explicit deduction guide (not needed as of C++20)
template<class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;


using Coord = int64_t;
using Point = Gfx_2d::Point<Coord>;

using Map = std::unordered_map<std::string, Point>;

struct OP_AT {
    std::string dst;
    Point px;
};

struct OP_FROM {
    std::string dst;
    std::string src;
    Gfx_2d::Direction offset;
};

struct OP_BETWEEN {
    std::string dst;
    std::string src1;
    std::string src2;
};

using OP = std::variant<OP_AT, OP_FROM, OP_BETWEEN>;
using OPS = std::unordered_map<std::string, OP>;


Point process(OPS ops, std::string const& ID)
{
    Map world;

    for (; !ops.empty();) {
        OPS output;

        for (auto const& [_, iop] : ops) {
            std::visit(
                    overloaded{
                            [&](OP_AT op) { world.emplace(op.dst, op.px); },
                            [&](OP_FROM op)
                            {
                                auto it{world.find(op.src)};
                                if (it == world.end()) {
                                    output.emplace(op.dst, op);
                                }
                                else {
                                    world.emplace(op.dst, it->second + op.offset);
                                }
                            },
                            [&](OP_BETWEEN op)
                            {
                                auto it1{world.find(op.src1)};
                                auto it2{world.find(op.src2)};
                                if (it1 == world.end() || it2 == world.end()) {
                                    output.emplace(op.dst, op);
                                }
                                else {
                                    auto diff{it2->second - it1->second};
                                    diff.dx /= 2;
                                    diff.dy /= 2;
                                    world.emplace(op.dst, it1->second + diff);
                                }
                            }},
                    iop);


            if (world.contains(ID)) {
                break;
            }
        }

        if (world.contains(ID)) {
            break;
        }

        std::swap(ops, output);
    }

    return world.at(ID);
}

void dive(OPS const& ops, OPS& oops, std::string const& id)
{
    std::vector<std::string> to_see;

    if (oops.contains(id)) return;

    std::visit(
            overloaded{
                    [&](OP_AT op) { oops.emplace(op.dst, op); },
                    [&](OP_FROM op) { to_see.emplace_back(op.src); },
                    [&](OP_BETWEEN op)
                    {
                        to_see.emplace_back(op.src1);
                        to_see.emplace_back(op.src2);
                    }},
            ops.at(id));

    for (auto const& s : to_see) {
        dive(ops, oops, s);
    }
}


void part1(OPS const& ops)
{
    OPS oops;
    dive(ops, oops, "SHOVEL");

    const auto px{process(std::move(ops), "SHOVEL")};
    fmt::println("1: {},{}", px.x, px.y);
}


void part2(OPS const& ops)
{
    OPS iops;
    for (auto [_, xop] : ops) {
        std::visit(
                overloaded{
                        [&](OP_AT op) { iops.emplace(op.dst, op); },
                        [&](OP_FROM op)
                        {
                            iops.emplace(op.dst, op);
                            std::swap(op.dst, op.src);
                            op.offset *= -1;
                            iops.emplace(op.dst, op);
                        },
                        [&](OP_BETWEEN op) { iops.emplace(op.dst, op); }},
                xop);
    }

    OPS oops;
    dive(iops, oops, "X");

    const auto px{process(std::move(ops), "X")};
    fmt::println("2: {},{}", px.x, px.y);
}

int main()
{
    static const boost::regex RX1("([A-Z]+) is at (\\d+),(\\d+)");
    static const boost::regex RX2("([A-Z]+) is ([+-]\\d+),([+-]\\d+) from ([A-Z]+)");
    static const boost::regex RX3("([A-Z]+) is between ([A-Z]+) and ([A-Z]+)");

    OPS ops;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            break;
        }

        boost::smatch m;
        if (boost::regex_match(line, m, RX1)) {
            OP_AT op;
            op.dst = m.str(1);
            op.px.x = std::stoll(m.str(2));
            op.px.y = std::stoll(m.str(3));
            ops.emplace(op.dst, std::move(op));
        }
        else if (boost::regex_match(line, m, RX2)) {
            OP_FROM op;
            op.dst = m.str(1);
            op.src = m.str(4);
            op.offset.dx += std::stoll(m.str(2));
            op.offset.dy += std::stoll(m.str(3));
            ops.emplace(op.dst, std::move(op));
        }
        else if (boost::regex_match(line, m, RX3)) {
            OP_BETWEEN op;
            op.dst = m.str(1);
            op.src1 = m.str(2);
            op.src2 = m.str(3);
            ops.emplace(op.dst, std::move(op));
        }
    }

    part1(ops);
    part2(ops);

    return 0;
}
