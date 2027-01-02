#include "../../include/Graph/Dijkstra.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using Vertex = Dijkstra::Vertex;
using Distance = Dijkstra::Distance;

void check(bool ok, const char* message) {
    if (!ok) {
        throw std::runtime_error(message);
    }
}

// ============================================================
// Path validation
// ============================================================

void validate_path(const WeightedGraph& g,
                   const Dijkstra& d,
                   Vertex source,
                   Vertex target,
                   Distance expected) {
    check(d.has_path_to(target),
          "Expected reachable vertex");

    check(d.dist_to(target) == expected,
          "Shortest distance mismatch");

    const auto path = d.shortest_path_to(target);

    check(!path.empty(),
          "Empty path for reachable vertex");

    check(path.front() == source,
          "Incorrect path source");

    check(path.back() == target,
          "Incorrect path destination");

    std::vector<bool> visited(g.vertex_count(), false);

    for (Vertex v : path) {
        check(v < g.vertex_count(),
              "Invalid vertex in path");

        check(!visited[v],
              "Cycle in shortest path");

        visited[v] = true;
    }

    Distance total = 0;

    for (std::size_t i = 1; i < path.size(); ++i) {
        Vertex from = path[i - 1];
        Vertex to = path[i];

        bool found = false;

        for (const auto& edge : g.neighbors(from)) {
            if (edge.to == to) {
                total += edge.weight;
                found = true;
                break;
            }
        }

        check(found, "Nonexistent edge in path");
    }

    check(total == expected,
          "Returned path weight mismatch");
}

void expect_unreachable(const Dijkstra& d, Vertex v) {
    check(!d.has_path_to(v),
          "Unreachable vertex marked reachable");

    try {
        d.dist_to(v);
        check(false, "Accepted unreachable distance query");
    } catch (const std::invalid_argument&) {}

    try {
        d.shortest_path_to(v);
        check(false, "Accepted unreachable path query");
    } catch (const std::invalid_argument&) {}
}

// ============================================================
// Single vertex
// ============================================================

void test_single_vertex() {
    WeightedGraph g(1);
    Dijkstra d(g, 0);

    check(d.has_path_to(0),
          "Source must be reachable");

    check(d.dist_to(0) == 0,
          "Source distance");

    check(d.shortest_path_to(0) == std::vector<Vertex>{0},
          "Source path");
}

// ============================================================
// Isolated vertices
// ============================================================

void test_isolated_vertices() {
    WeightedGraph g(5);
    Dijkstra d(g, 2);

    for (Vertex v = 0; v < 5; ++v) {
        if (v == 2) {
            validate_path(g, d, 2, v, 0);
        } else {
            expect_unreachable(d, v);
        }
    }
}

// ============================================================
// Single edge
// ============================================================

void test_single_edge() {
    WeightedGraph g(2);

    g.add_edge(0, 1, 42);

    Dijkstra a(g, 0);
    Dijkstra b(g, 1);

    validate_path(g, a, 0, 1, 42);
    validate_path(g, b, 1, 0, 42);
}

// ============================================================
// Linear graph
// ============================================================

void test_linear_graph() {
    WeightedGraph g(5);

    g.add_edge(0, 1, 10);
    g.add_edge(1, 2, 20);
    g.add_edge(2, 3, 30);
    g.add_edge(3, 4, 40);

    Dijkstra d(g, 0);

    validate_path(g, d, 0, 0, 0);
    validate_path(g, d, 0, 1, 10);
    validate_path(g, d, 0, 2, 30);
    validate_path(g, d, 0, 3, 60);
    validate_path(g, d, 0, 4, 100);

    check(d.shortest_path_to(4) ==
          std::vector<Vertex>{0, 1, 2, 3, 4},
          "Linear graph path mismatch");
}

// ============================================================
// Indirect path shorter than direct edge
// ============================================================

void test_indirect_path() {
    WeightedGraph g(4);

    g.add_edge(0, 1, 100);
    g.add_edge(0, 2, 2);
    g.add_edge(2, 3, 3);
    g.add_edge(3, 1, 4);

    Dijkstra d(g, 0);

    validate_path(g, d, 0, 1, 9);
    validate_path(g, d, 0, 2, 2);
    validate_path(g, d, 0, 3, 5);

    check(d.shortest_path_to(1) ==
          std::vector<Vertex>{0, 2, 3, 1},
          "Failed to replace direct path");
}

// ============================================================
// Repeated relaxation
// ============================================================

void test_repeated_relaxation() {
    WeightedGraph g(6);

    g.add_edge(0, 1, 100);
    g.add_edge(0, 2, 10);
    g.add_edge(0, 3, 20);
    g.add_edge(0, 4, 30);

    g.add_edge(2, 1, 70);
    g.add_edge(3, 1, 40);
    g.add_edge(4, 1, 5);

    g.add_edge(1, 5, 1);

    Dijkstra d(g, 0);

    validate_path(g, d, 0, 1, 35);
    validate_path(g, d, 0, 2, 10);
    validate_path(g, d, 0, 3, 20);
    validate_path(g, d, 0, 4, 30);
    validate_path(g, d, 0, 5, 36);

    check(d.shortest_path_to(5) ==
          std::vector<Vertex>{0, 4, 1, 5},
          "Incorrect predecessor after relaxation");
}

// ============================================================
// Equal shortest paths
// ============================================================

void test_equal_paths() {
    WeightedGraph g(4);

    g.add_edge(0, 1, 2);
    g.add_edge(0, 2, 2);
    g.add_edge(1, 3, 3);
    g.add_edge(2, 3, 3);

    Dijkstra d(g, 0);

    validate_path(g, d, 0, 3, 5);

    auto path = d.shortest_path_to(3);

    check(path == std::vector<Vertex>{0, 1, 3} ||
          path == std::vector<Vertex>{0, 2, 3},
          "Invalid equal-cost shortest path");
}

// ============================================================
// Zero-weight edges
// ============================================================

void test_zero_weights() {
    WeightedGraph g(5);

    g.add_edge(0, 1, 0);
    g.add_edge(1, 2, 0);
    g.add_edge(2, 3, 0);
    g.add_edge(3, 4, 5);
    g.add_edge(0, 4, 100);

    Dijkstra d(g, 0);

    validate_path(g, d, 0, 0, 0);
    validate_path(g, d, 0, 1, 0);
    validate_path(g, d, 0, 2, 0);
    validate_path(g, d, 0, 3, 0);
    validate_path(g, d, 0, 4, 5);
}

void test_zero_weight_cycle() {
    WeightedGraph g(5);

    g.add_edge(0, 1, 0);
    g.add_edge(1, 2, 0);
    g.add_edge(2, 0, 0);
    g.add_edge(2, 3, 5);
    g.add_edge(3, 4, 1);

    Dijkstra d(g, 0);

    validate_path(g, d, 0, 0, 0);
    validate_path(g, d, 0, 1, 0);
    validate_path(g, d, 0, 2, 0);
    validate_path(g, d, 0, 3, 5);
    validate_path(g, d, 0, 4, 6);
}

// ============================================================
// Disconnected graph
// ============================================================

void test_disconnected_graph() {
    WeightedGraph g(8);

    g.add_edge(0, 1, 10);
    g.add_edge(1, 2, 20);

    g.add_edge(3, 4, 5);
    g.add_edge(4, 5, 6);

    Dijkstra d(g, 0);

    validate_path(g, d, 0, 0, 0);
    validate_path(g, d, 0, 1, 10);
    validate_path(g, d, 0, 2, 30);

    for (Vertex v = 3; v < 8; ++v) {
        expect_unreachable(d, v);
    }
}

// ============================================================
// Nonzero source
// ============================================================

void test_nonzero_source() {
    WeightedGraph g(5);

    g.add_edge(0, 1, 2);
    g.add_edge(1, 2, 3);
    g.add_edge(2, 3, 4);
    g.add_edge(3, 4, 5);

    Dijkstra d(g, 2);

    validate_path(g, d, 2, 0, 5);
    validate_path(g, d, 2, 1, 3);
    validate_path(g, d, 2, 2, 0);
    validate_path(g, d, 2, 3, 4);
    validate_path(g, d, 2, 4, 9);

    check(d.shortest_path_to(0) ==
          std::vector<Vertex>{2, 1, 0},
          "Nonzero source path mismatch");
}

// ============================================================
// Large edge weights
// ============================================================

void test_large_weights() {
    WeightedGraph g(4);

    constexpr int max = std::numeric_limits<int>::max();

    g.add_edge(0, 1, max);
    g.add_edge(1, 2, max);
    g.add_edge(2, 3, max);

    Dijkstra d(g, 0);

    validate_path(g, d, 0, 1, max);
    validate_path(g, d, 0, 2, 2LL * max);
    validate_path(g, d, 0, 3, 3LL * max);
}

// ============================================================
// Negative edge rejection
// ============================================================

void test_negative_weights() {
    WeightedGraph g(4);

    g.add_edge(0, 1, 10);
    g.add_edge(1, 2, -5);

    try {
        Dijkstra d(g, 0);
        check(false, "Accepted negative edge");
    } catch (const std::invalid_argument&) {}
}

// ============================================================
// Invalid vertices
// ============================================================

void test_invalid_vertices() {
    WeightedGraph g(5);

    for (Vertex v : {
        Vertex{5},
        Vertex{100},
        std::numeric_limits<Vertex>::max()
    }) {
        try {
            Dijkstra d(g, v);
            check(false, "Accepted invalid source");
        } catch (const std::out_of_range&) {}

        Dijkstra d(g, 0);

        try {
            d.has_path_to(v);
            check(false, "Accepted invalid reachability query");
        } catch (const std::out_of_range&) {}

        try {
            d.dist_to(v);
            check(false, "Accepted invalid distance query");
        } catch (const std::out_of_range&) {}

        try {
            d.shortest_path_to(v);
            check(false, "Accepted invalid path query");
        } catch (const std::out_of_range&) {}
    }

    try {
        WeightedGraph empty(0);
        Dijkstra d(empty, 0);
        check(false, "Accepted empty graph source");
    } catch (const std::out_of_range&) {}
}

// ============================================================
// Independent searches
// ============================================================

void test_independent_searches() {
    WeightedGraph g(5);

    g.add_edge(0, 1, 10);
    g.add_edge(1, 2, 20);
    g.add_edge(2, 3, 30);
    g.add_edge(3, 4, 40);

    Dijkstra a(g, 0);
    Dijkstra b(g, 2);
    Dijkstra c(g, 4);

    validate_path(g, a, 0, 4, 100);
    validate_path(g, b, 2, 4, 70);
    validate_path(g, c, 4, 0, 100);

    validate_path(g, a, 0, 2, 30);
    validate_path(g, b, 2, 0, 30);
    validate_path(g, c, 4, 2, 70);
}

// ============================================================
// Large graph
// ============================================================

void test_large_graph() {
    constexpr Vertex n = 100000;

    WeightedGraph g(n);

    for (Vertex i = 0; i + 1 < n; ++i) {
        g.add_edge(i, i + 1, 3);
    }

    Dijkstra d(g, 0);

    for (Vertex i = 0; i < n; ++i) {
        check(d.has_path_to(i),
              "Large graph unreachable vertex");

        check(d.dist_to(i) ==
              3LL * static_cast<Distance>(i),
              "Large graph distance mismatch");
    }

    auto path = d.shortest_path_to(n - 1);

    check(path.size() == n,
          "Large graph path length");

    for (Vertex i = 0; i < n; ++i) {
        check(path[i] == i,
              "Large graph path mismatch");
    }
}

// ============================================================
// Randomized differential testing
// ============================================================

void test_randomized() {
    constexpr Vertex n = 80;
    constexpr Distance inf =
        std::numeric_limits<Distance>::max() / 4;

    std::mt19937 rng(61);

    for (int round = 0; round < 5; ++round) {
        WeightedGraph g(n);

        std::vector<std::vector<Distance>> dist(
            n, std::vector<Distance>(n, inf)
        );

        for (Vertex i = 0; i < n; ++i) {
            dist[i][i] = 0;
        }

        for (int i = 0; i < 300; ++i) {
            Vertex u = rng() % n;
            Vertex v = rng() % n;

            int weight = static_cast<int>(rng() % 101);

            if (u == v || dist[u][v] != inf) {
                continue;
            }

            g.add_edge(u, v, weight);

            dist[u][v] = weight;
            dist[v][u] = weight;
        }

        // Floyd-Warshall reference implementation

        for (Vertex k = 0; k < n; ++k) {
            for (Vertex i = 0; i < n; ++i) {
                for (Vertex j = 0; j < n; ++j) {
                    dist[i][j] = std::min(
                        dist[i][j],
                        dist[i][k] + dist[k][j]
                    );
                }
            }
        }

        for (Vertex source = 0; source < n; ++source) {
            Dijkstra d(g, source);

            for (Vertex target = 0; target < n; ++target) {
                if (dist[source][target] == inf) {
                    expect_unreachable(d, target);
                } else {
                    validate_path(
                        g,
                        d,
                        source,
                        target,
                        dist[source][target]
                    );
                }
            }
        }
    }
}

// ============================================================
// Main
// ============================================================

int main() {
    try {
        test_single_vertex();
        test_isolated_vertices();
        test_single_edge();
        test_linear_graph();

        test_indirect_path();
        test_repeated_relaxation();
        test_equal_paths();

        test_zero_weights();
        test_zero_weight_cycle();

        test_disconnected_graph();
        test_nonzero_source();
        test_large_weights();

        test_negative_weights();
        test_invalid_vertices();
        test_independent_searches();

        test_large_graph();
        test_randomized();

        std::cout << "All Dijkstra tests passed!\n";

    } catch (const std::exception& ex) {
        std::cerr
            << "Dijkstra TEST FAILED: "
            << ex.what() << '\n';

        return 1;
    }

    return 0;
}