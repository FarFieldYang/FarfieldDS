#include "../../include/Graph/BFS.hpp"

#include <algorithm>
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

void expect_order(const BFS& bfs,
                  const std::vector<Vertex>& expected) {
    check(bfs.order() == expected,
          "BFS traversal order mismatch");
}

void expect_distances(const BFS& bfs,
                      const std::vector<int>& expected) {
    for (Vertex i = 0; i < expected.size(); ++i) {
        check(bfs.dist_to(i) == expected[i],
              "Distance mismatch");

        check(bfs.reachable(i) == (expected[i] != -1),
              "Reachability mismatch");
    }
}

// ============================================================
// Single vertex
// ============================================================

void test_single_vertex() {
    Graph g(1);
    BFS bfs(g, 0);

    expect_order(bfs, {0});
    expect_distances(bfs, {0});
}

// ============================================================
// Isolated vertices
// ============================================================

void test_isolated_vertices() {
    Graph g(5);
    BFS bfs(g, 2);

    expect_order(bfs, {2});
    expect_distances(bfs, {-1, -1, 0, -1, -1});
}

// ============================================================
// Linear graph
// ============================================================

void test_linear_graph() {
    Graph g(6);

    for (Vertex i = 0; i < 5; ++i) {
        g.add_edge(i, i + 1);
    }

    BFS bfs(g, 0);

    expect_order(bfs, {0, 1, 2, 3, 4, 5});
    expect_distances(bfs, {0, 1, 2, 3, 4, 5});
}

// ============================================================
// Level order traversal
// ============================================================

void test_branching_graph() {
    Graph g(7);

    g.add_edge(0, 1);
    g.add_edge(0, 2);
    g.add_edge(1, 3);
    g.add_edge(1, 4);
    g.add_edge(2, 5);
    g.add_edge(2, 6);

    BFS bfs(g, 0);

    expect_order(
        bfs,
        {0, 1, 2, 3, 4, 5, 6}
    );

    expect_distances(
        bfs,
        {0, 1, 1, 2, 2, 2, 2}
    );
}

// ============================================================
// Neighbor insertion order
// ============================================================

void test_neighbor_order() {
    Graph g(6);

    g.add_edge(0, 4);
    g.add_edge(0, 2);
    g.add_edge(0, 5);
    g.add_edge(0, 1);
    g.add_edge(0, 3);

    BFS bfs(g, 0);

    expect_order(bfs, {0, 4, 2, 5, 1, 3});
    expect_distances(bfs, {0, 1, 1, 1, 1, 1});
}

// ============================================================
// Directed graph
// ============================================================

void test_directed_graph() {
    Graph g(5);

    g.add_edge(0, 1);
    g.add_edge(1, 2);
    g.add_edge(2, 3);
    g.add_edge(3, 4);

    BFS bfs(g, 2);

    expect_order(bfs, {2, 3, 4});
    expect_distances(bfs, {-1, -1, 0, 1, 2});
}

// ============================================================
// Cycles
// ============================================================

void test_cycle() {
    Graph g(5);

    g.add_edge(0, 1);
    g.add_edge(1, 2);
    g.add_edge(2, 3);
    g.add_edge(3, 4);
    g.add_edge(4, 0);

    BFS bfs(g, 0);

    expect_order(bfs, {0, 1, 2, 3, 4});
    expect_distances(bfs, {0, 1, 2, 3, 4});
}

// ============================================================
// Multiple paths to the same vertex
// ============================================================

void test_converging_paths() {
    Graph g(5);

    g.add_edge(0, 1);
    g.add_edge(0, 2);
    g.add_edge(1, 3);
    g.add_edge(2, 3);
    g.add_edge(3, 4);

    BFS bfs(g, 0);

    expect_order(bfs, {0, 1, 2, 3, 4});
    expect_distances(bfs, {0, 1, 1, 2, 3});
}

// ============================================================
// Shortest path
// ============================================================

void test_shortest_path() {
    Graph g(7);

    g.add_edge(0, 1);
    g.add_edge(1, 2);
    g.add_edge(2, 3);
    g.add_edge(3, 4);
    g.add_edge(4, 5);

    g.add_edge(0, 6);
    g.add_edge(6, 5);

    BFS bfs(g, 0);

    check(bfs.dist_to(5) == 2,
          "Failed to find shortest path");

    expect_order(bfs, {0, 1, 6, 2, 5, 3, 4});

    expect_distances(bfs, {0, 1, 2, 3, 4, 2, 1});
}

// ============================================================
// Disconnected graph
// ============================================================

void test_disconnected_graph() {
    Graph g(8);

    g.add_edge(0, 1);
    g.add_edge(1, 2);
    g.add_edge(3, 4);
    g.add_edge(4, 5);

    BFS bfs(g, 0);

    expect_order(bfs, {0, 1, 2});

    expect_distances(
        bfs,
        {0, 1, 2, -1, -1, -1, -1, -1}
    );
}

// ============================================================
// Complex graph
// ============================================================

void test_complex_graph() {
    Graph g(8);

    g.add_edge(0, 2);
    g.add_edge(0, 1);
    g.add_edge(2, 4);
    g.add_edge(2, 3);
    g.add_edge(4, 1);
    g.add_edge(1, 3);
    g.add_edge(1, 5);
    g.add_edge(3, 0);
    g.add_edge(5, 4);
    g.add_edge(6, 0);

    BFS bfs(g, 0);

    expect_order(
        bfs,
        {0, 2, 1, 4, 3, 5}
    );

    expect_distances(
        bfs,
        {0, 1, 1, 2, 2, 2, -1, -1}
    );
}

// ============================================================
// Independent searches
// ============================================================

void test_independent_searches() {
    Graph g(5);

    g.add_edge(0, 1);
    g.add_edge(1, 2);
    g.add_edge(2, 3);
    g.add_edge(3, 4);

    BFS a(g, 0);
    BFS b(g, 2);
    BFS c(g, 4);

    expect_distances(a, {0, 1, 2, 3, 4});
    expect_distances(b, {-1, -1, 0, 1, 2});
    expect_distances(c, {-1, -1, -1, -1, 0});
}

// ============================================================
// Invalid vertices
// ============================================================

void test_invalid_vertices() {
    Graph g(5);

    for (Vertex v : {
        Vertex{5},
        Vertex{100},
        std::numeric_limits<Vertex>::max()
    }) {
        try {
            BFS bfs(g, v);
            check(false, "Accepted invalid source");
        } catch (const std::out_of_range&) {}

        BFS bfs(g, 0);

        try {
            bfs.reachable(v);
            check(false, "Accepted invalid reachable query");
        } catch (const std::out_of_range&) {}

        try {
            bfs.dist_to(v);
            check(false, "Accepted invalid distance query");
        } catch (const std::out_of_range&) {}
    }

    try {
        Graph empty(0);
        BFS bfs(empty, 0);
        check(false, "Accepted empty graph source");
    } catch (const std::out_of_range&) {}
}

// ============================================================
// Large graph
// ============================================================

void test_large_graph() {
    constexpr Vertex n = 100000;

    Graph g(n);

    for (Vertex i = 0; i + 1 < n; ++i) {
        g.add_edge(i, i + 1);
    }

    BFS bfs(g, 0);

    check(bfs.order().size() == n,
          "Large graph traversal size");

    for (Vertex i = 0; i < n; ++i) {
        check(bfs.dist_to(i) == static_cast<int>(i),
              "Large graph distance mismatch");

        check(bfs.order()[i] == i,
              "Large graph traversal order");
    }
}

// ============================================================
// Randomized shortest path testing
// ============================================================

void test_randomized() {
    constexpr Vertex n = 100;
    constexpr int inf = 1000000;

    Graph g(n);
    std::mt19937 rng(61);

    std::vector<std::vector<int>> dist(
        n, std::vector<int>(n, inf)
    );

    for (Vertex i = 0; i < n; ++i) {
        dist[i][i] = 0;
    }

    for (int i = 0; i < 300; ++i) {
        Vertex u = rng() % n;
        Vertex v = rng() % n;

        g.add_edge(u, v);

        if (u != v) {
            dist[u][v] = 1;
        }
    }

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

    for (Vertex start = 0; start < n; ++start) {
        BFS bfs(g, start);

        std::vector<bool> seen(n, false);
        int previous = -1;

        for (Vertex v : bfs.order()) {
            check(v < n,
                  "Invalid vertex in traversal");

            check(!seen[v],
                  "Duplicate vertex in traversal");

            seen[v] = true;

            check(bfs.dist_to(v) >= previous,
                  "Traversal distance decreased");

            previous = bfs.dist_to(v);
        }

        for (Vertex v = 0; v < n; ++v) {
            int expected = dist[start][v] == inf
                ? -1
                : dist[start][v];

            check(bfs.dist_to(v) == expected,
                  "Random shortest distance mismatch");

            check(bfs.reachable(v) == (expected != -1),
                  "Random reachability mismatch");

            check(seen[v] == (expected != -1),
                  "Random traversal contents mismatch");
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
        test_linear_graph();
        test_branching_graph();
        test_neighbor_order();
        test_directed_graph();
        test_cycle();
        test_converging_paths();
        test_shortest_path();
        test_disconnected_graph();
        test_complex_graph();
        test_independent_searches();
        test_invalid_vertices();
        test_large_graph();
        test_randomized();

        std::cout << "All BFS tests passed!\n";

    } catch (const std::exception& ex) {
        std::cerr
            << "BFS TEST FAILED: "
            << ex.what() << '\n';

        return 1;
    }

    return 0;
}