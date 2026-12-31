#include "../../include/Graph/WeightedGraph.hpp"

#include <cstddef>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using Vertex = WeightedGraph::Vertex;
using Edge = WeightedGraph::Edge;
using ExpectedEdge = std::pair<Vertex, int>;

void check(bool ok, const char* message) {
    if (!ok) {
        throw std::runtime_error(message);
    }
}

void expect_neighbors(
    const WeightedGraph& g,
    Vertex v,
    const std::vector<ExpectedEdge>& expected
) {
    const auto& actual = g.neighbors(v);

    check(actual.size() == expected.size(),
          "Neighbor count mismatch");

    for (std::size_t i = 0; i < expected.size(); ++i) {
        check(actual[i].to == expected[i].first,
              "Neighbor vertex mismatch");

        check(actual[i].weight == expected[i].second,
              "Edge weight mismatch");
    }
}

// ============================================================
// Construction
// ============================================================

void test_initial_state() {
    WeightedGraph g(10);

    check(g.vertex_count() == 10,
          "Initial vertex count");

    for (Vertex i = 0; i < 10; ++i) {
        check(g.neighbors(i).empty(),
              "Initial adjacency list not empty");
    }
}

void test_empty_graph() {
    WeightedGraph g(0);

    check(g.vertex_count() == 0,
          "Empty graph vertex count");

    try {
        g.neighbors(0);
        check(false, "Accepted vertex in empty graph");
    } catch (const std::out_of_range&) {}

    try {
        g.add_edge(0, 1, 10);
        check(false, "Accepted edge in empty graph");
    } catch (const std::out_of_range&) {}
}

// ============================================================
// Basic edge insertion
// ============================================================

void test_single_edge() {
    WeightedGraph g(3);

    g.add_edge(0, 1, 42);

    expect_neighbors(g, 0, {{1, 42}});
    expect_neighbors(g, 1, {{0, 42}});
    expect_neighbors(g, 2, {});

    check(g.vertex_count() == 3,
          "Edge insertion changed vertex count");
}

void test_basic_edges() {
    WeightedGraph g(5);

    g.add_edge(0, 1, 10);
    g.add_edge(0, 2, 20);
    g.add_edge(1, 3, 30);
    g.add_edge(2, 4, 40);

    expect_neighbors(g, 0, {{1, 10}, {2, 20}});
    expect_neighbors(g, 1, {{0, 10}, {3, 30}});
    expect_neighbors(g, 2, {{0, 20}, {4, 40}});
    expect_neighbors(g, 3, {{1, 30}});
    expect_neighbors(g, 4, {{2, 40}});
}

// ============================================================
// Undirected edge symmetry
// ============================================================

void test_undirected_edges() {
    WeightedGraph g(4);

    g.add_edge(3, 0, 15);
    g.add_edge(2, 1, 25);

    expect_neighbors(g, 0, {{3, 15}});
    expect_neighbors(g, 1, {{2, 25}});
    expect_neighbors(g, 2, {{1, 25}});
    expect_neighbors(g, 3, {{0, 15}});
}

// ============================================================
// Insertion order
// ============================================================

void test_insertion_order() {
    WeightedGraph g(10);

    g.add_edge(0, 7, 70);
    g.add_edge(0, 3, 30);
    g.add_edge(0, 9, 90);
    g.add_edge(0, 1, 10);
    g.add_edge(0, 5, 50);

    expect_neighbors(g, 0, {
        {7, 70},
        {3, 30},
        {9, 90},
        {1, 10},
        {5, 50}
    });
}

void test_reverse_insertion_order() {
    WeightedGraph g(6);

    g.add_edge(3, 0, 30);
    g.add_edge(0, 5, 50);
    g.add_edge(1, 0, 10);
    g.add_edge(0, 2, 20);
    g.add_edge(4, 0, 40);

    expect_neighbors(g, 0, {
        {3, 30},
        {5, 50},
        {1, 10},
        {2, 20},
        {4, 40}
    });
}

// ============================================================
// Duplicate edges
// ============================================================

void test_duplicate_edges() {
    WeightedGraph g(3);

    for (int i = 0; i < 1000; ++i) {
        g.add_edge(0, 1, 10);
    }

    expect_neighbors(g, 0, {{1, 10}});
    expect_neighbors(g, 1, {{0, 10}});
}

void test_duplicate_different_weights() {
    WeightedGraph g(3);

    g.add_edge(0, 1, 10);
    g.add_edge(0, 1, 20);
    g.add_edge(0, 1, 30);
    g.add_edge(0, 1, -5);

    expect_neighbors(g, 0, {{1, 10}});
    expect_neighbors(g, 1, {{0, 10}});
}

void test_reverse_duplicate_edges() {
    WeightedGraph g(3);

    g.add_edge(0, 1, 10);
    g.add_edge(1, 0, 20);
    g.add_edge(1, 0, 30);

    expect_neighbors(g, 0, {{1, 10}});
    expect_neighbors(g, 1, {{0, 10}});
}

void test_duplicate_order() {
    WeightedGraph g(6);

    g.add_edge(0, 3, 30);
    g.add_edge(0, 1, 10);
    g.add_edge(0, 5, 50);
    g.add_edge(3, 0, 99);
    g.add_edge(0, 2, 20);
    g.add_edge(0, 1, 88);

    expect_neighbors(g, 0, {
        {3, 30},
        {1, 10},
        {5, 50},
        {2, 20}
    });
}

// ============================================================
// Self-loops
// ============================================================

void test_self_loops() {
    WeightedGraph g(10);

    for (Vertex i = 0; i < 10; ++i) {
        g.add_edge(i, i, 100);

        check(g.neighbors(i).empty(),
              "Self-loop accepted");
    }

    g.add_edge(0, 1, 10);
    g.add_edge(0, 0, 20);
    g.add_edge(0, 2, 30);

    expect_neighbors(g, 0, {
        {1, 10},
        {2, 30}
    });
}

// ============================================================
// Weight handling
// ============================================================

void test_zero_weight() {
    WeightedGraph g(3);

    g.add_edge(0, 1, 0);
    g.add_edge(1, 2, 0);

    expect_neighbors(g, 0, {{1, 0}});
    expect_neighbors(g, 1, {{0, 0}, {2, 0}});
    expect_neighbors(g, 2, {{1, 0}});
}

void test_negative_weights() {
    WeightedGraph g(4);

    g.add_edge(0, 1, -10);
    g.add_edge(1, 2, -20);
    g.add_edge(2, 3, -30);

    expect_neighbors(g, 0, {{1, -10}});
    expect_neighbors(g, 1, {{0, -10}, {2, -20}});
    expect_neighbors(g, 2, {{1, -20}, {3, -30}});
    expect_neighbors(g, 3, {{2, -30}});
}

void test_boundary_weights() {
    WeightedGraph g(4);

    int min = std::numeric_limits<int>::min();
    int max = std::numeric_limits<int>::max();

    g.add_edge(0, 1, min);
    g.add_edge(0, 2, max);
    g.add_edge(0, 3, 0);

    expect_neighbors(g, 0, {
        {1, min},
        {2, max},
        {3, 0}
    });

    expect_neighbors(g, 1, {{0, min}});
    expect_neighbors(g, 2, {{0, max}});
    expect_neighbors(g, 3, {{0, 0}});
}

void test_equal_weights() {
    WeightedGraph g(5);

    g.add_edge(0, 1, 10);
    g.add_edge(0, 2, 10);
    g.add_edge(0, 3, 10);
    g.add_edge(0, 4, 10);

    expect_neighbors(g, 0, {
        {1, 10},
        {2, 10},
        {3, 10},
        {4, 10}
    });
}

// ============================================================
// Invalid vertices
// ============================================================

void test_invalid_vertices() {
    WeightedGraph g(5);

    g.add_edge(0, 1, 10);

    for (Vertex v : {
        Vertex{5},
        Vertex{100},
        std::numeric_limits<Vertex>::max()
    }) {
        try {
            g.add_edge(v, 0, 10);
            check(false, "Accepted invalid source");
        } catch (const std::out_of_range&) {}

        try {
            g.add_edge(0, v, 10);
            check(false, "Accepted invalid destination");
        } catch (const std::out_of_range&) {}

        try {
            g.neighbors(v);
            check(false, "Accepted invalid neighbors query");
        } catch (const std::out_of_range&) {}
    }

    check(g.vertex_count() == 5,
          "Invalid operation changed vertex count");

    expect_neighbors(g, 0, {{1, 10}});
    expect_neighbors(g, 1, {{0, 10}});

    for (Vertex i = 2; i < 5; ++i) {
        expect_neighbors(g, i, {});
    }
}

// ============================================================
// Graph structures
// ============================================================

void test_cycle() {
    WeightedGraph g(4);

    g.add_edge(0, 1, 10);
    g.add_edge(1, 2, 20);
    g.add_edge(2, 3, 30);
    g.add_edge(3, 0, 40);

    expect_neighbors(g, 0, {{1, 10}, {3, 40}});
    expect_neighbors(g, 1, {{0, 10}, {2, 20}});
    expect_neighbors(g, 2, {{1, 20}, {3, 30}});
    expect_neighbors(g, 3, {{2, 30}, {0, 40}});
}

void test_disconnected_graph() {
    WeightedGraph g(8);

    g.add_edge(0, 1, 10);
    g.add_edge(1, 2, 20);

    g.add_edge(3, 4, 30);
    g.add_edge(4, 5, 40);

    expect_neighbors(g, 0, {{1, 10}});
    expect_neighbors(g, 1, {{0, 10}, {2, 20}});
    expect_neighbors(g, 2, {{1, 20}});

    expect_neighbors(g, 3, {{4, 30}});
    expect_neighbors(g, 4, {{3, 30}, {5, 40}});
    expect_neighbors(g, 5, {{4, 40}});

    expect_neighbors(g, 6, {});
    expect_neighbors(g, 7, {});
}

void test_complete_graph() {
    constexpr Vertex n = 100;

    WeightedGraph g(n);

    for (Vertex i = 0; i < n; ++i) {
        for (Vertex j = i + 1; j < n; ++j) {
            g.add_edge(i, j, static_cast<int>(i + j));
        }
    }

    std::size_t total_degree = 0;

    for (Vertex i = 0; i < n; ++i) {
        std::vector<ExpectedEdge> expected;

        for (Vertex j = 0; j < n; ++j) {
            if (i != j) {
                expected.emplace_back(
                    j, static_cast<int>(i + j)
                );
            }
        }

        expect_neighbors(g, i, expected);

        check(g.neighbors(i).size() == n - 1,
              "Complete graph degree mismatch");

        total_degree += g.neighbors(i).size();
    }

    check(total_degree == n * (n - 1),
          "Complete graph total degree mismatch");
}

// ============================================================
// Large sparse graph
// ============================================================

void test_large_graph() {
    constexpr Vertex n = 100000;

    WeightedGraph g(n);

    for (Vertex i = 0; i + 1 < n; ++i) {
        g.add_edge(i, i + 1, static_cast<int>(i));
    }

    check(g.vertex_count() == n,
          "Large graph vertex count");

    expect_neighbors(g, 0, {{1, 0}});

    expect_neighbors(g, n - 1, {
        {n - 2, static_cast<int>(n - 2)}
    });

    for (Vertex i = 1; i + 1 < n; ++i) {
        expect_neighbors(g, i, {
            {i - 1, static_cast<int>(i - 1)},
            {i + 1, static_cast<int>(i)}
        });
    }
}

// ============================================================
// Randomized differential testing
// ============================================================

void test_randomized() {
    constexpr Vertex n = 200;

    WeightedGraph g(n);

    std::mt19937 rng(61);
    std::uniform_int_distribution<int> weights(-10000, 10000);

    std::vector<std::vector<std::optional<int>>> matrix(
        n, std::vector<std::optional<int>>(n)
    );

    std::vector<std::vector<ExpectedEdge>> expected(n);

    for (int i = 1; i <= 100000; ++i) {
        Vertex u = rng() % n;
        Vertex v = rng() % n;
        int weight = weights(rng);

        g.add_edge(u, v, weight);

        if (u != v && !matrix[u][v].has_value()) {
            matrix[u][v] = weight;
            matrix[v][u] = weight;

            expected[u].emplace_back(v, weight);
            expected[v].emplace_back(u, weight);
        }

        check(g.vertex_count() == n,
              "Random vertex count mismatch");

        if (i % 1000 == 0) {
            for (Vertex j = 0; j < n; ++j) {
                expect_neighbors(g, j, expected[j]);
            }
        }
    }

    std::size_t total_degree = 0;
    std::size_t edge_count = 0;

    for (Vertex u = 0; u < n; ++u) {
        expect_neighbors(g, u, expected[u]);

        total_degree += g.neighbors(u).size();

        for (Vertex v = u + 1; v < n; ++v) {
            if (matrix[u][v].has_value()) {
                ++edge_count;
            }
        }
    }

    check(total_degree == 2 * edge_count,
          "Undirected graph degree sum mismatch");
}

// ============================================================
// Main
// ============================================================

int main() {
    try {
        test_initial_state();
        test_empty_graph();

        test_single_edge();
        test_basic_edges();
        test_undirected_edges();

        test_insertion_order();
        test_reverse_insertion_order();

        test_duplicate_edges();
        test_duplicate_different_weights();
        test_reverse_duplicate_edges();
        test_duplicate_order();

        test_self_loops();

        test_zero_weight();
        test_negative_weights();
        test_boundary_weights();
        test_equal_weights();

        test_invalid_vertices();

        test_cycle();
        test_disconnected_graph();
        test_complete_graph();

        test_large_graph();
        test_randomized();

        std::cout << "All WeightedGraph tests passed!\n";

    } catch (const std::exception& ex) {
        std::cerr
            << "WeightedGraph TEST FAILED: "
            << ex.what() << '\n';

        return 1;
    }

    return 0;
}