#include "../../include/Graph/Graph.hpp"

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using Vertex = Graph::Vertex;

void check(bool ok, const char* message) {
    if (!ok) {
        throw std::runtime_error(message);
    }
}

void expect_neighbors(const Graph& g,
                      Vertex v,
                      const std::vector<Vertex>& expected) {
    check(g.neighbors(v) == expected,
          "Neighbors mismatch");
}

// ============================================================
// Construction
// ============================================================

void test_initial_state() {
    Graph g(10);

    check(g.vertex_count() == 10,
          "Initial vertex count");

    for (Vertex i = 0; i < 10; ++i) {
        check(g.neighbors(i).empty(),
              "Initial adjacency list not empty");
    }
}

void test_empty_graph() {
    Graph g(0);

    check(g.vertex_count() == 0,
          "Empty graph vertex count");

    try {
        g.neighbors(0);
        check(false, "Accepted vertex in empty graph");
    } catch (const std::out_of_range&) {}

    try {
        g.add_edge(0, 1);
        check(false, "Accepted edge in empty graph");
    } catch (const std::out_of_range&) {}
}

// ============================================================
// Basic edge insertion
// ============================================================

void test_basic_edges() {
    Graph g(5);

    g.add_edge(0, 1);
    g.add_edge(0, 2);
    g.add_edge(1, 3);
    g.add_edge(2, 4);

    expect_neighbors(g, 0, {1, 2});
    expect_neighbors(g, 1, {3});
    expect_neighbors(g, 2, {4});
    expect_neighbors(g, 3, {});
    expect_neighbors(g, 4, {});

    check(g.vertex_count() == 5,
          "Edge insertion changed vertex count");
}

void test_directed_edges() {
    Graph g(3);

    g.add_edge(0, 1);

    expect_neighbors(g, 0, {1});
    expect_neighbors(g, 1, {});

    g.add_edge(1, 0);

    expect_neighbors(g, 0, {1});
    expect_neighbors(g, 1, {0});
}

void test_insertion_order() {
    Graph g(10);

    g.add_edge(0, 7);
    g.add_edge(0, 3);
    g.add_edge(0, 9);
    g.add_edge(0, 1);
    g.add_edge(0, 5);

    expect_neighbors(g, 0, {7, 3, 9, 1, 5});
}

// ============================================================
// Duplicate edges and self-loops
// ============================================================

void test_duplicate_edges() {
    Graph g(5);

    for (int i = 0; i < 1000; ++i) {
        g.add_edge(0, 1);
    }

    expect_neighbors(g, 0, {1});
    expect_neighbors(g, 1, {});
}

void test_duplicate_order() {
    Graph g(6);

    g.add_edge(0, 3);
    g.add_edge(0, 1);
    g.add_edge(0, 5);
    g.add_edge(0, 3);
    g.add_edge(0, 2);
    g.add_edge(0, 1);
    g.add_edge(0, 5);

    expect_neighbors(g, 0, {3, 1, 5, 2});
}

void test_self_loops() {
    Graph g(10);

    for (Vertex i = 0; i < 10; ++i) {
        g.add_edge(i, i);

        check(g.neighbors(i).empty(),
              "Self-loop accepted");
    }

    g.add_edge(0, 1);
    g.add_edge(0, 0);
    g.add_edge(0, 2);

    expect_neighbors(g, 0, {1, 2});
}

// ============================================================
// Boundary and invalid vertices
// ============================================================

void test_boundary_vertices() {
    Graph g(100);

    g.add_edge(0, 99);
    g.add_edge(99, 0);

    expect_neighbors(g, 0, {99});
    expect_neighbors(g, 99, {0});
}

void test_invalid_vertices() {
    Graph g(5);

    g.add_edge(0, 1);

    for (Vertex v : {
        Vertex{5},
        Vertex{100},
        std::numeric_limits<Vertex>::max()
    }) {
        try {
            g.add_edge(v, 0);
            check(false, "Accepted invalid source");
        } catch (const std::out_of_range&) {}

        try {
            g.add_edge(0, v);
            check(false, "Accepted invalid destination");
        } catch (const std::out_of_range&) {}

        try {
            g.neighbors(v);
            check(false, "Accepted invalid neighbors query");
        } catch (const std::out_of_range&) {}
    }

    check(g.vertex_count() == 5,
          "Invalid operation changed vertex count");

    expect_neighbors(g, 0, {1});
}

// ============================================================
// Graph structures
// ============================================================

void test_cycle() {
    Graph g(4);

    g.add_edge(0, 1);
    g.add_edge(1, 2);
    g.add_edge(2, 3);
    g.add_edge(3, 0);

    expect_neighbors(g, 0, {1});
    expect_neighbors(g, 1, {2});
    expect_neighbors(g, 2, {3});
    expect_neighbors(g, 3, {0});
}

void test_disconnected_graph() {
    Graph g(8);

    g.add_edge(0, 1);
    g.add_edge(1, 2);

    g.add_edge(3, 4);
    g.add_edge(4, 5);

    expect_neighbors(g, 0, {1});
    expect_neighbors(g, 1, {2});
    expect_neighbors(g, 2, {});

    expect_neighbors(g, 3, {4});
    expect_neighbors(g, 4, {5});
    expect_neighbors(g, 5, {});

    expect_neighbors(g, 6, {});
    expect_neighbors(g, 7, {});
}

void test_complete_graph() {
    constexpr Vertex n = 100;

    Graph g(n);

    for (Vertex i = 0; i < n; ++i) {
        for (Vertex j = 0; j < n; ++j) {
            g.add_edge(i, j);
        }
    }

    for (Vertex i = 0; i < n; ++i) {
        std::vector<Vertex> expected;

        for (Vertex j = 0; j < n; ++j) {
            if (i != j) {
                expected.push_back(j);
            }
        }

        expect_neighbors(g, i, expected);

        check(g.neighbors(i).size() == n - 1,
              "Complete graph degree mismatch");
    }
}

// ============================================================
// Large sparse graph
// ============================================================

void test_large_graph() {
    constexpr Vertex n = 100000;

    Graph g(n);

    for (Vertex i = 0; i + 1 < n; ++i) {
        g.add_edge(i, i + 1);
    }

    check(g.vertex_count() == n,
          "Large graph vertex count");

    for (Vertex i = 0; i + 1 < n; ++i) {
        expect_neighbors(g, i, {i + 1});
    }

    expect_neighbors(g, n - 1, {});
}

// ============================================================
// Randomized differential testing
// ============================================================

void test_randomized() {
    constexpr Vertex n = 200;

    Graph g(n);

    std::vector<std::vector<bool>> matrix(
        n, std::vector<bool>(n, false)
    );

    std::vector<std::vector<Vertex>> expected(n);

    std::mt19937 rng(61);

    for (int i = 1; i <= 100000; ++i) {
        Vertex from = rng() % n;
        Vertex to = rng() % n;

        g.add_edge(from, to);

        if (from != to && !matrix[from][to]) {
            matrix[from][to] = true;
            expected[from].push_back(to);
        }

        check(g.vertex_count() == n,
              "Random vertex count mismatch");

        if (i % 1000 == 0) {
            for (Vertex v = 0; v < n; ++v) {
                expect_neighbors(g, v, expected[v]);
            }
        }
    }

    for (Vertex v = 0; v < n; ++v) {
        expect_neighbors(g, v, expected[v]);
    }
}

// ============================================================
// Main
// ============================================================

int main() {
    try {
        test_initial_state();
        test_empty_graph();

        test_basic_edges();
        test_directed_edges();
        test_insertion_order();

        test_duplicate_edges();
        test_duplicate_order();
        test_self_loops();

        test_boundary_vertices();
        test_invalid_vertices();

        test_cycle();
        test_disconnected_graph();
        test_complete_graph();

        test_large_graph();
        test_randomized();

        std::cout << "All Graph tests passed!\n";

    } catch (const std::exception& ex) {
        std::cerr
            << "Graph TEST FAILED: "
            << ex.what() << '\n';

        return 1;
    }

    return 0;
}