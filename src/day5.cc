#include <algorithm>
#include <fmt/core.h>
#include <fmt/ranges.h>

#include <boost/algorithm/string/classification.hpp>
#include <boost/algorithm/string/constants.hpp>
#include <boost/algorithm/string/split.hpp>
#include <boost/container_hash/hash.hpp>

#include <cassert>
#include <iostream>
#include <unordered_set>
#include <sstream>
#include <string>

using OpList = std::vector<std::string>;

uint64_t process(OpList const& ops, unsigned max_len)
{
    std::unordered_set<std::string> nums1;
    nums1.emplace("");

    for (unsigned len{1}; len <= (max_len ? max_len : std::numeric_limits<unsigned>::max()); ++len) {

        std::unordered_set<std::string> nums2;
        for (auto const& v1 : nums1) {
            std::string bck{v1};

            for (auto const& op : ops) {
                std::string val{v1};

                if (op.size() == 1) {
                    val += op;
                }
                else if (op.at(0) == '*' && !val.empty()) {
                    uint64_t v{std::stoull(val)};
                    v *= std::stoull(op.substr(1));
                    val = std::to_string(v);
                }
                else if (op.at(0) == '/' && !val.empty()) {
                    uint64_t v{std::stoull(val)};
                    v /= std::stoull(op.substr(1));
                    val = std::to_string(v);
                }
                else if (op.at(0) == 'b' && !val.empty()) {
                    val.resize(val.size() - 1);
                }
                else if (op.at(0) == 'o' && !val.empty()) {
                    uint64_t v{std::stoull(val)};
                    std::stringstream ss;
                    ss << std::oct << v;
                    val = ss.str();
                }
                else if (op.at(1) == '-') {
                    if (val.empty()) {
                        val = "0";
                    }
                    const char from = op.at(0);
                    const char to = op.at(3);
                    for (auto& c : val) {
                        if (c == from) {
                            c = to;
                        }
                    }
                }

                if (val == "0") {
                    val.clear();
                }
                else if (val.size() > 4) {
                    val = std::move(bck);
                }

                nums2.emplace(val);
            }
        }

        std::vector<std::string> o;
        o.reserve(nums2.size());

        for (auto x : nums2) {
            if (!nums1.contains(x))
                o.emplace_back(std::move(x));
        }

        if (o.empty()) {
            // No more changes, we're done.
            break;
        }

        for (auto v : o) {
            nums1.emplace(std::move(v));
        }
    }

    return std::ranges::fold_left(
            nums1,
            0ULL,
            [](uint64_t res, std::string const& val) { return res + (val.empty() ? 0ULL : std::stoull(val)); });
}

int main()
{
    std::string line;
    if (std::getline(std::cin, line)) {
        if (!line.empty()) {
            OpList ops;

            boost::algorithm::split(ops, line, boost::algorithm::is_any_of(" []"), boost::token_compress_on);
            std::erase(ops, "");

            fmt::println("1: {}", process(ops, 3));
            fmt::println("2: {}", process(ops, 0));

            return 0;
        }
    }

    return 1;
}
