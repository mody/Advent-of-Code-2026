#include "point2d.h"

#include <fmt/core.h>

#include <cassert>
#include <iostream>
#include <limits>
#include <string>
#include <unordered_set>

using Coord = int64_t;
using Point = Gfx_2d::Point<Coord>;

struct Map
{
    void insert(Point px) { points.emplace(std::move(px)); }


    void minmax()
    {
        min_x = min_y = std::numeric_limits<Coord>::max();
        max_x = max_y = std::numeric_limits<Coord>::min();

        for (auto const& px : points) {
            min_x = std::min(min_x, px.x);
            min_y = std::min(min_y, px.y);
            max_x = std::max(max_x, px.x);
            max_y = std::max(max_y, px.y);
        }
    }

    bool check_rect(Point const& from, Point const& to) const
    {
        return points.contains(from) && points.contains(to) && points.contains(Point{from.x, to.y})
                && points.contains(Point{to.x, from.y});
    }

    void part1() const
    {
        uint64_t count{0};

        for (auto const& from : points) {
            if (from.x == max_x || from.y == max_y)
                continue;
            auto to{from + Gfx_2d::BottomRight};
            for (; to.x <= max_x && to.y <= max_y;) {
                if (check_rect(from, to))
                    ++count;
                to += Gfx_2d::BottomRight;
            }
        }

        fmt::println("1: {}", count);
    }

    void part2() const
    {
        uint64_t count{0};

        for (auto const& from : points) {
            if (from.x == max_x || from.y == max_y)
                continue;

            for (auto to{from}; to.y <= max_y; to += Gfx_2d::Down) {
                to.x = from.x;
                for (to += Gfx_2d::Right; to.x <= max_x; to += Gfx_2d::Right) {

                    const auto dx{to.x - from.x};
                    const auto dy{to.y - from.y};

                    const auto to2{to + Gfx_2d::Direction{-dy, dx}};
                    const auto to3{to2 + Gfx_2d::Direction{-dx, -dy}};

                    if (!points.contains(to) || !points.contains(to2) || !points.contains(to3))
                        continue;

                    ++count;
                }
            }
        }

        fmt::println("2: {}", count);
    }

protected:
    std::unordered_set<Point> points;

    Coord min_x, min_y, max_x, max_y;
};

int main()
{
    Map mapa;

    {
        Coord y{0};
        std::string line;
        while (std::getline(std::cin, line)) {
            if (line.empty()) {
                break;
            }
            Coord x{0};
            for (auto const& c : line) {
                if (c == '#') {
                    mapa.insert({x, y});
                }
                ++x;
            }


            ++y;
        }
    }

    mapa.minmax();
    mapa.part1();
    mapa.part2();

    return 0;
}
