#include "../../include/Graph/DFS.hpp"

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

void expect_order(const DFS& dfs,
                  const std::vector<Vertex>& pre,
                  const std::vector<Vertex>& post) {
    check(dfs.pre_order() == pre,
          "DFS preorder mismatch");

    check(dfs.post_order() == post,
          "DFS postorder mismatch");
}

// ============================================================
// Single vertex
// ============================================================

void test_single_vertex() {
    Graph g(1);
    DFS dfs(g, 0);

    check(dfs.reachable(0),
          "Source must be reachable");

    expect_order(dfs, {0}, {0});
}

// ============================================================
// Isolated vertices
// ============================================================

void test_isolated_vertices() {
    Graph g(10);
    DFS dfs(g, 5);

    for (Vertex i = 0; i < 10; ++i) {
        check(dfs.reachable(i) == (i == 5),
              "Isolated vertex reachability");
    }

    expect_order(dfs, {5}, {5});
}

// ============================================================
// Linear graph
// ============================================================

void test_linear_graph() {
    Graph g(6);

    for (Vertex i = 0; i < 5; ++i) {
        g.add_edge(i, i + 1);
    }

    DFS dfs(g, 0);

    expect_order(
        dfs,
        {0, 1, 2, 3, 4, 5},
        {5, 4, 3, 2, 1, 0}
    );

    for (Vertex i = 0; i < 6; ++i) {
        check(dfs.reachable(i),
              "Linear graph unreachable vertex");
    }
}

// ============================================================
// Branching graph
// ============================================================

void test_branching_graph() {
    Graph g(7);

    g.add_edge(0, 1);
    g.add_edge(0, 2);
    g.add_edge(1, 3);
    g.add_edge(1, 4);
    g.add_edge(2, 5);
    g.add_edge(2, 6);

    DFS dfs(g, 0);

    expect_order(
        dfs,
        {0, 1, 3, 4, 2, 5, 6},
        {3, 4, 1, 5, 6, 2, 0}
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

    DFS dfs(g, 0);

    expect_order(
        dfs,
        {0, 4, 2, 5, 1, 3},
        {4, 2, 5, 1, 3, 0}
    );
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

    DFS dfs(g, 2);

    check(!dfs.reachable(0),
          "Incorrect reverse reachability");

    check(!dfs.reachable(1),
          "Incorrect reverse reachability");

    check(dfs.reachable(2),
          "Source unreachable");

    check(dfs.reachable(4),
          "Destination unreachable");

    expect_order(dfs, {2, 3, 4}, {4, 3, 2});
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

    DFS dfs(g, 0);

    expect_order(
        dfs,
        {0, 1, 2, 3, 4},
        {4, 3, 2, 1, 0}
    );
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

    DFS dfs(g, 0);

    expect_order(
        dfs,
        {0, 1, 3, 4, 2},
        {4, 3, 1, 2, 0}
    );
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

    DFS dfs(g, 0);

    for (Vertex i = 0; i < 8; ++i) {
        check(dfs.reachable(i) == (i < 3),
              "Disconnected graph reachability");
    }

    expect_order(dfs, {0, 1, 2}, {2, 1, 0});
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

    DFS dfs(g, 0);

    expect_order(
        dfs,
        {0, 2, 4, 1, 3, 5},
        {3, 5, 1, 4, 2, 0}
    );

    check(!dfs.reachable(6),
          "Reverse edge incorrectly traversed");

    check(!dfs.reachable(7),
          "Isolated vertex reached");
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

    DFS a(g, 0);
    DFS b(g, 2);
    DFS c(g, 4);

    check(a.reachable(0) && a.reachable(4),
          "First search corrupted");

    check(!b.reachable(0) && b.reachable(4),
          "Second search corrupted");

    check(!c.reachable(3) && c.reachable(4),
          "Third search corrupted");

    expect_order(c, {4}, {4});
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
            DFS dfs(g, v);
            check(false, "Accepted invalid source");
        } catch (const std::out_of_range&) {}

        DFS dfs(g, 0);

        try {
            dfs.reachable(v);
            check(false, "Accepted invalid query");
        } catch (const std::out_of_range&) {}
    }

    try {
        Graph empty(0);
        DFS dfs(empty, 0);
        check(false, "Accepted empty graph source");
    } catch (const std::out_of_range&) {}
}

// ============================================================
// Randomized reachability testing
// ============================================================

void test_randomized() {
    constexpr Vertex n = 100;

    Graph g(n);
    std::mt19937 rng(61);

    std::vector<std::vector<bool>> reach(
        n, std::vector<bool>(n, false)
    );

    for (Vertex i = 0; i < n; ++i) {
        reach[i][i] = true;
    }

    for (int i = 0; i < 250; ++i) {
        Vertex u = rng() % n;
        Vertex v = rng() % n;

        g.add_edge(u, v);
        reach[u][v] = true;
    }

    for (Vertex k = 0; k < n; ++k) {
        for (Vertex i = 0; i < n; ++i) {
            for (Vertex j = 0; j < n; ++j) {
                if (reach[i][k] && reach[k][j]) {
                    reach[i][j] = true;
                }
            }
        }
    }

    for (Vertex start = 0; start < n; ++start) {
        DFS dfs(g, start);

        std::vector<Vertex> expected;

        for (Vertex v = 0; v < n; ++v) {
            check(dfs.reachable(v) == reach[start][v],
                  "Random reachability mismatch");

            if (reach[start][v]) {
                expected.push_back(v);
            }
        }

        auto pre = dfs.pre_order();
        auto post = dfs.post_order();

        check(!pre.empty() && pre.front() == start,
              "Incorrect preorder source");

        check(!post.empty() && post.back() == start,
              "Incorrect postorder source");

        std::sort(pre.begin(), pre.end());
        std::sort(post.begin(), post.end());

        check(pre == expected,
              "Random preorder contents mismatch");

        check(post == expected,
              "Random postorder contents mismatch");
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
        test_disconnected_graph();
        test_complex_graph();
        test_independent_searches();
        test_invalid_vertices();
        test_randomized();

        std::cout << "All DFS tests passed!\n";

    } catch (const std::exception& ex) {
        std::cerr
            << "DFS TEST FAILED: "
            << ex.what() << '\n';

        return 1;
    }

    return 0;
}