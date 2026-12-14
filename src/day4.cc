#include <fmt/core.h>
#include <fmt/ranges.h>

#include <cassert>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using Lines = std::vector<std::string>;

unsigned process(std::string const& line)
{
    uint64_t total{0};

    const auto orig_len{line.size()};
    std::string buf{line};
    buf.resize(2 * orig_len, '?');

    for (unsigned i{1}; i <= orig_len; ++i) {
        bool ok{true};
        const unsigned cols = ((orig_len / i) + ((orig_len % i) != 0));
        for (unsigned j{0}; j < i; ++j) {
            std::set<char> counts;
            for (unsigned k{0}; k < cols; ++k) {
                counts.emplace(buf.at(k * i + j));
            }

            if (counts.size() == 1) {
                // always ok
            }
            else if (counts.size() == 2 && counts.contains('?')) {
                // ok
            }
            else {
                // not ok
                ok = false;
                break;
            }
        }
        if (ok) {
            total += i;
            break;
        }
    }

    return total;
}


void part1(Lines const& lines)
{
    uint64_t total{0};

    for (auto const& line : lines) {
        total += process(line);
    }

    fmt::println("1: {}", total);
}

void part2(Lines const& lines)
{
    std::stringstream ss;
    for (auto const& line : lines) {
        ss << line;
    }

    fmt::println("2: {}", process(ss.str()));
}



int main()
{
    Lines lines;

    std::string line;
    while(std::getline(std::cin, line)) {
        if (line.empty()) {
            break;
        }
        lines.emplace_back(std::move(line));
    }

    part1(lines);
    part2(lines);

    return 0;
}
