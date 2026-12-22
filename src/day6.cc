#include "point2d.h"

#include <cmath>
#include <fmt/core.h>
#include <fmt/ranges.h>

#include <boost/algorithm/string/classification.hpp>
#include <boost/algorithm/string/constants.hpp>
#include <boost/algorithm/string/split.hpp>

#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/detail/adjacency_list.hpp>
#include <boost/graph/dijkstra_shortest_paths_no_color_map.hpp>
#include <boost/graph/graph_selectors.hpp>

#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <ranges>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>

using Coord = int;
using Point = Gfx_2d::Point<Coord>;

using Tree = std::map<unsigned, std::set<unsigned>>;

void process(Tree const& tree)
{
    using EdgeWeight = boost::property<boost::edge_weight_t, unsigned>;
    using VertexDistance = boost::property<boost::vertex_distance_t, unsigned>;
    using Graph = boost::adjacency_list<boost::vecS, boost::vecS, boost::directedS, VertexDistance, EdgeWeight>;
    using Vertex = boost::graph_traits<Graph>::vertex_descriptor;

    Graph g;

    std::map<unsigned, Vertex> id2vertex;
    std::map<Vertex, unsigned> vertex2id;

    std::map<unsigned, unsigned> corners;

    for (auto const& k : std::views::keys(tree)) {
        auto v{boost::add_vertex(g)};
        id2vertex.emplace(k, v);
        vertex2id.emplace(v, k);
    }

    for (auto const& [k, children] : tree) {
        if (children.size() == 2) {
            corners.emplace(k, 0);
        }

        for (auto const& c : children) {
            boost::add_edge(id2vertex.at(k), id2vertex.at(c), EdgeWeight{1}, g);
        }
    }

    const unsigned top_left = corners.begin()->first;
    corners.erase(top_left);

    auto fill_corners = [&](const unsigned start)
    {
        auto dist_map = boost::get(boost::vertex_distance, g);
        std::vector<Vertex> pred(boost::num_vertices(g));
        boost::dijkstra_shortest_paths_no_color_map(
                g, id2vertex.at(start), boost::distance_map(dist_map).predecessor_map(&pred[0]));

        for (auto& [c, dist] : corners) {
            dist = dist_map[id2vertex.at(c)];
        }
    };

    fill_corners(top_left);

    const unsigned bottom_right = [&]()
    {
        const auto oppositeIt{std::ranges::max_element(
                corners, [](auto const& lhs, auto const& rhs) { return lhs.second < rhs.second; })};
        return oppositeIt->first;
    }();

    corners.erase(bottom_right);

    const unsigned top_right = corners.begin()->first;
    corners.erase(top_right);

    const unsigned bottom_left = corners.begin()->first;
    corners.erase(bottom_left);

    auto get_route = [&](const unsigned from, const unsigned to) -> std::vector<unsigned>
    {
        auto dist_map = boost::get(boost::vertex_distance, g);
        std::vector<Vertex> pred(boost::num_vertices(g));
        boost::dijkstra_shortest_paths_no_color_map(
                g, id2vertex.at(from), boost::distance_map(dist_map).predecessor_map(&pred[0]));

        std::vector<unsigned> result;

        for (Vertex v{id2vertex.at(to)}; v != id2vertex.at(from); v = pred[v]) {
            result.emplace_back(vertex2id.at(v));
        }
        result.emplace_back(from);
        std::ranges::reverse(result);
        return result;
    };

    {
        auto const& r1{get_route(top_left, top_right)};
        auto const& r2{get_route(bottom_left, bottom_right)};

        const unsigned top_mid{r1.at(r1.size() / 2)};
        const unsigned bottom_mid{r2.at(r2.size() / 2)};

        auto const& r3{get_route(top_mid, bottom_mid)};

        fmt::println("1: {}", r3.at(r3.size() / 2));
    }

    using Corners = std::tuple<unsigned, unsigned, unsigned, unsigned>;
    const std::vector<Corners> corners2 = {
        {top_left, top_right, bottom_right, bottom_left},
        {top_right, bottom_right, bottom_left, top_left},
        {bottom_right, bottom_left, top_left, top_right},
        {bottom_left, top_left, top_right, bottom_right},
        {top_left, bottom_left, bottom_right, top_right},
        {bottom_left, bottom_right, top_right, top_left},
        {bottom_right, top_right, top_left, bottom_left},
        {top_right, top_left, bottom_left, bottom_right},
    };

    const static Point PX1{30,47}, PX2{59,29}, PX3{35,56};
    const static Gfx_2d::Direction DX2_1{PX2-PX1}, DX3_1{PX3-PX1};

    std::map<unsigned, Point> id2point;

    for (auto const& setup : corners2) {
        auto const& r1{get_route(std::get<0>(setup), std::get<1>(setup))};
        auto const& r2{get_route(std::get<3>(setup), std::get<2>(setup))};

        Point px{0, 0};
        for (auto const& [top, bottom] : std::views::zip(r1, r2)) {
            id2point.emplace(top, px);
            ++px.y;
            for (auto const& node : get_route(top, bottom)) {
                if (node == top || node == bottom)
                    continue;
                id2point.emplace(node, px);
                ++px.y;
            }
            id2point.emplace(bottom, px);

            px.y = 0;
            ++px.x;
        }

        const Gfx_2d::Direction dx2_1{id2point.at(2) - id2point.at(1)}, dx3_1{id2point.at(3) - id2point.at(1)};
        if (std::signbit(DX2_1.dx) == std::signbit(dx2_1.dx) && std::signbit(DX2_1.dy) == std::signbit(dx2_1.dy)
            && std::signbit(DX3_1.dx) == std::signbit(dx3_1.dx) && std::signbit(DX3_1.dy) == std::signbit(dx3_1.dy))
        {
            break;
        }

        id2point.clear();
    }

    const auto px2026_1 {PX1 + (id2point.at(2026) - id2point.at(1))};
    const auto px2026_2 {PX2 + (id2point.at(2026) - id2point.at(2))};
    const auto px2026_3 {PX3 + (id2point.at(2026) - id2point.at(3))};
    if (px2026_1 == px2026_2 && px2026_2 == px2026_3) {
        fmt::println("2: {},{}", px2026_1.y, px2026_1.x);
    }
}


int main()
{
    Tree tree;

    std::string line;
    while(std::getline(std::cin, line)) {
        if (line.empty()) {
            break;
        }
        const auto mid{line.find('-')};
        unsigned from = std::stoul(line.substr(0, mid));

        std::vector<std::string> children;
        boost::algorithm::split(
                children, line.substr(mid + 1), boost::algorithm::is_any_of(","), boost::token_compress_on);

        for (auto const& v : children) {
            const unsigned to = std::stoul(v);
            tree.insert({from, {}}).first->second.insert(to);
            tree.insert({to, {}}).first->second.insert(from);
        }
    }

    process(tree);

    return 0;
}
