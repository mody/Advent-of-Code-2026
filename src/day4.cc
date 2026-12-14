#include <fmt/core.h>
#include <fmt/ranges.h>

#include <cassert>
#include <iostream>
#include <set>
#include <string>
#include <vector>

using Lines = std::vector<std::string>;

void part1(Lines const& lines)
{
    uint64_t total{0};

    for (auto const& line : lines) {
        const auto orig_len{line.size()};
        std::string buf{line};
        buf.resize(2 * orig_len, '?');

        //  fmt::println("in: {}, len: {}, buf: {}", line, orig_len, buf);

        for (unsigned i{1}; i <= orig_len; ++i) {
            bool ok{true};
            const unsigned cols = ((orig_len / i) + ((orig_len % i) != 0));
            //  fmt::println("Split by {}, row {}", i, cols);
            for (unsigned j{0}; j < i; ++j) {
                std::set<char> counts;
                for (unsigned k{0}; k < cols; ++k) {
                    counts.emplace(buf.at(k * i + j));
                }

                //  fmt::println("Column {} contains {}", j, counts);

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
                //  fmt::println("{} : {}", line, i);
                total += i;
                break;
            }
        }
    }

    fmt::println("1: {}", total);
    // 7259 TOO LOW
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

    return 0;
}
