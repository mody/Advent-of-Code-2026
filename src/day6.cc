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
#include <utility>

// 7-8
// 6-9,8
// 1-4,6
// 5-7,6,2
// 9-2,4
// 3-1
// 8-3

using Tree = std::map<unsigned, std::set<unsigned>>;

void part1(Tree const& tree)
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
            fmt::print("{}->{}: {}\n", start, c, dist);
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
        return result;
    };

    auto const& r1{get_route(top_left, top_right)};
    auto const& r2{get_route(bottom_left, bottom_right)};

    const unsigned top_mid{r1.at(r1.size()/2)};
    const unsigned bottom_mid{r2.at(r2.size()/2)};

    auto const& r3{get_route(top_mid, bottom_mid)};

    fmt::println("1: {}", r3.at(r3.size()/2));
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

    part1(tree);

    return 0;
}
