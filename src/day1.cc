#include <fmt/core.h>
#include <fmt/ranges.h>

#include <algorithm>
#include <cassert>
#include <iostream>
#include <ranges>
#include <string>
#include <unordered_map>
#include <vector>

using Data = std::vector<unsigned>;

void process(Data const& data)
{
    std::unordered_map<unsigned, unsigned> counts;

    for (auto const& s : data) {
        counts.emplace(s, 0U).first->second += 1;
    }

    std::vector<std::pair<unsigned, unsigned>> result;
    for (auto const& [k, v] : counts) {
        result.emplace_back(k, v);
    }

    std::ranges::sort(result, [](auto const& a, auto const& b) { return a.second > b.second; });

    fmt::print(
            "1: {}\n",
            std::ranges::fold_left(
                    result | std::views::take(3),
                    1ULL,
                    [](uint64_t current, std::pair<unsigned, unsigned> val) { return current * val.first; }));

    std::ranges::reverse(result);

    fmt::print(
            "2: {}\n",
            std::ranges::fold_left(
                    result | std::views::take(3),
                    1ULL,
                    [](uint64_t current, std::pair<unsigned, unsigned> val) { return current * val.first; }));
}


int main()
{
    Data data;

    std::string line;
    while(std::getline(std::cin, line)) {
        if (line.empty()) {
            break;
        }
        data.emplace_back(std::stoi(line));
    }

    process(data);

    return 0;
}
