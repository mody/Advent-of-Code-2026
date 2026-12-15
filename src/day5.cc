#include <fmt/core.h>
#include <fmt/ranges.h>

#include <boost/algorithm/string/classification.hpp>
#include <boost/algorithm/string/constants.hpp>
#include <boost/algorithm/string/split.hpp>

#include <cassert>
#include <iostream>
#include <set>
#include <sstream>
#include <string>

//  [9] [*9] [/2] [1->9] [oct] [bksp]
//  [/3] [7] [*9] [0->1] [9] [*6] [bksp] [1->9] [oct]

void part1(std::vector<std::string> const& ops)
{
    std::vector<std::vector<std::string>> all_ops;

    auto can_be_first = [](const std::string& s) -> bool
    {
        if (s.size() == 1) { // && std::isdigit(s.at(0))) {
            return true;
        }
        else if (s.size() == 4 && std::isdigit(s.at(0)) && s.at(0) == '0') {
            return true;
        }
        return false;
    };

    for (auto const& op : ops) {
        if (can_be_first(op)) {
            all_ops.emplace_back(std::vector<std::string>{op});
        }
    }

    for (auto const& op1 : ops) {
        if (can_be_first(op1)) {
            for (auto const& op2 : ops) {
                all_ops.emplace_back(std::vector<std::string>{op1, op2});
            }
        }
    }

    for (auto const& op1 : ops) {
        if (can_be_first(op1)) {
            for (auto const& op2 : ops) {
                for (auto const& op3 : ops) {
                all_ops.emplace_back(std::vector<std::string>{op1, op2, op3});
                }
            }
        }
    }

    std::set<uint64_t> nums;

    for (auto const& op : all_ops)
    {
        std::string val;
        for (auto const& i : op) {
            if (i.size() == 1) {
                val += i;
            } else if (i.at(0) == '*' && !val.empty()) {
                uint64_t v{std::stoull(val)};
                v *= std::stoull(i.substr(1));
                val = std::to_string(v);
            } else if (i.at(0) == '/' && !val.empty()) {
                uint64_t v{std::stoull(val)};
                v /= std::stoull(i.substr(1));
                val = std::to_string(v);
            } else if (i.at(0) == 'b' && !val.empty()) {
                val.resize(val.size() - 1);
            } else if (i.at(0) == 'o' && !val.empty()) {
                uint64_t v{std::stoull(val)};
                std::stringstream ss;
                ss << std::oct << v;
                val = ss.str();
            } else if (i.at(1) == '-') {
                if (val.empty()) {
                    val = "0";
                }
                const char from = i.at(0);
                const char to = i.at(3);
                for (auto& c : val) {
                    if (c == from) {
                        c = to;
                    }
                }
            }

            if (val == "0") {
                val.clear();
            }
        }
        if (!val.empty()) {
            nums.emplace(std::stoull(val));
        }
    }

    fmt::println("1: {}", std::ranges::fold_left(nums, 0ULL, std::plus<uint64_t>()));
}

int main()
{
    std::vector<std::string> ops;

    std::string line;
    while(std::getline(std::cin, line)) {
        if (line.empty()) {
            break;
        }
        boost::algorithm::split(ops, line, boost::algorithm::is_any_of(" []"), boost::token_compress_on);
        std::erase(ops, "");
    }

    part1(ops);

    return 0;
}
