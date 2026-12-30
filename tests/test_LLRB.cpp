#include "../include/LLRB.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <random>
#include <set>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

using Tree = LLRB<int>;

static_assert(!std::is_copy_constructible_v<Tree>);
static_assert(!std::is_copy_assignable_v<Tree>);

void check(bool ok, const char* message) {
    if (!ok) {
        throw std::runtime_error(message);
    }
}

struct LLRBTest {
    using Node = Tree::Node;

    // ============================================================
    // Construction
    // ============================================================

    static void test_initial_state() {
        Tree t;

        check(t.root_ == nullptr,
              "Initial root");

        check(!t.is_red(nullptr),
              "Null node must be black");

        Node red{1, true, nullptr, nullptr};
        Node black{2, false, nullptr, nullptr};

        check(t.is_red(&red),
              "Red node detection");

        check(!t.is_red(&black),
              "Black node detection");
    }

    // ============================================================
    // Color flip
    // ============================================================

    static void test_flip_colors() {
        Tree t;

        Node left{10, true, nullptr, nullptr};
        Node right{30, true, nullptr, nullptr};
        Node root{20, false, &left, &right};

        t.flip_colors(&root);

        check(root.is_red,
              "Parent should become red");

        check(!left.is_red && !right.is_red,
              "Children should become black");

        check(root.left == &left && root.right == &right,
              "Color flip changed structure");

        t.flip_colors(&root);

        check(!root.is_red,
              "Parent color not restored");

        check(left.is_red && right.is_red,
              "Children colors not restored");

        check(root.value == 20 &&
              left.value == 10 &&
              right.value == 30,
              "Color flip changed values");
    }

    // ============================================================
    // Left rotation
    // ============================================================

    static void test_rotate_left() {
        Tree t;

        for (bool red : {false, true}) {
            Node a{10, false, nullptr, nullptr};
            Node b{30, false, nullptr, nullptr};
            Node c{50, false, nullptr, nullptr};

            Node right{40, true, &b, &c};
            Node root{20, red, &a, &right};

            Node* result = t.rotate_left(&root);

            check(result == &right,
                  "Left rotation: wrong root");

            check(result->left == &root,
                  "Left rotation: wrong left child");

            check(result->right == &c,
                  "Left rotation: lost subtree C");

            check(root.left == &a,
                  "Left rotation: lost subtree A");

            check(root.right == &b,
                  "Left rotation: wrong subtree B");

            check(result->is_red == red,
                  "Left rotation: new root color");

            check(root.is_red,
                  "Left rotation: old root color");

            check(!a.is_red && !b.is_red && !c.is_red,
                  "Left rotation: subtree colors changed");

            check(root.value == 20 && right.value == 40,
                  "Left rotation: values changed");
        }
    }

    static void test_rotate_left_simple() {
        Tree t;

        for (bool red : {false, true}) {
            Node right{20, true, nullptr, nullptr};
            Node root{10, red, nullptr, &right};

            Node* result = t.rotate_left(&root);

            check(result == &right,
                  "Simple left rotation root");

            check(result->left == &root && !result->right,
                  "Simple left rotation children");

            check(!root.left && !root.right,
                  "Simple left rotation old root");

            check(result->is_red == red && root.is_red,
                  "Simple left rotation colors");
        }
    }

    // ============================================================
    // Right rotation
    // ============================================================

    static void test_rotate_right() {
        Tree t;

        for (bool red : {false, true}) {
            Node a{10, false, nullptr, nullptr};
            Node b{30, false, nullptr, nullptr};
            Node c{50, false, nullptr, nullptr};

            Node left{20, true, &a, &b};
            Node root{40, red, &left, &c};

            Node* result = t.rotate_right(&root);

            check(result == &left,
                  "Right rotation: wrong root");

            check(result->right == &root,
                  "Right rotation: wrong right child");

            check(result->left == &a,
                  "Right rotation: lost subtree A");

            check(root.right == &c,
                  "Right rotation: lost subtree C");

            check(root.left == &b,
                  "Right rotation: wrong subtree B");

            check(result->is_red == red,
                  "Right rotation: new root color");

            check(root.is_red,
                  "Right rotation: old root color");

            check(!a.is_red && !b.is_red && !c.is_red,
                  "Right rotation: subtree colors changed");

            check(root.value == 40 && left.value == 20,
                  "Right rotation: values changed");
        }
    }

    static void test_rotate_right_simple() {
        Tree t;

        for (bool red : {false, true}) {
            Node left{10, true, nullptr, nullptr};
            Node root{20, red, &left, nullptr};

            Node* result = t.rotate_right(&root);

            check(result == &left,
                  "Simple right rotation root");

            check(result->right == &root && !result->left,
                  "Simple right rotation children");

            check(!root.left && !root.right,
                  "Simple right rotation old root");

            check(result->is_red == red && root.is_red,
                  "Simple right rotation colors");
        }
    }

    // ============================================================
    // LLRB invariant validation
    // ============================================================

    static int validate(const Node* node,
                        std::vector<int>& values,
                        std::set<const Node*>& visited) {
        if (!node) {
            return 0;
        }

        check(visited.insert(node).second,
              "Cycle or shared child detected");

        check(!node->right || !node->right->is_red,
              "Right-leaning red link");

        if (node->is_red) {
            check(!node->left || !node->left->is_red,
                  "Consecutive red links");

            check(!node->right || !node->right->is_red,
                  "Consecutive red links");
        }

        int left_height = validate(
            node->left, values, visited
        );

        values.push_back(node->value);

        int right_height = validate(
            node->right, values, visited
        );

        check(left_height == right_height,
              "Black height mismatch");

        return left_height + !node->is_red;
    }

    static void expect_contents(const Tree& t,
                                const std::set<int>& ref) {
        check(!t.root_ || !t.root_->is_red,
              "Root must be black");

        std::vector<int> values;
        std::set<const Node*> visited;

        validate(t.root_, values, visited);

        check(values.size() == ref.size(),
              "Node count mismatch");

        check(std::equal(values.begin(), values.end(),
                         ref.begin(), ref.end()),
              "Inorder traversal mismatch");
    }

    static void test_sequence(const std::vector<int>& input) {
        Tree t;
        std::set<int> ref;

        expect_contents(t, ref);

        for (int value : input) {
            t.insert(value);
            ref.insert(value);

            expect_contents(t, ref);
        }
    }

    // ============================================================
    // Basic insertion
    // ============================================================

    static void test_basic_insertions() {
        test_sequence({});
        test_sequence({10});

        test_sequence({10, 20});
        test_sequence({20, 10});

        test_sequence({10, 20, 30});
        test_sequence({30, 20, 10});
        test_sequence({30, 10, 20});
        test_sequence({10, 30, 20});
        test_sequence({20, 10, 30});
        test_sequence({20, 30, 10});
    }

    static void test_duplicates() {
        Tree t;

        for (int i = 0; i < 1000; ++i) {
            t.insert(42);
        }

        expect_contents(t, {42});

        test_sequence({
            10, 20, 30, 10, 20, 30,
            40, 50, 40, 50, 10, 10
        });
    }

    static void test_boundary_values() {
        int min = std::numeric_limits<int>::min();
        int max = std::numeric_limits<int>::max();

        test_sequence({
            0, min, max, -1, 1,
            min + 1, max - 1, min, max
        });
    }

    // ============================================================
    // Upward propagation
    // ============================================================

    static void test_upward_propagation() {
        test_sequence({
            1, 2, 3, 4, 5, 6, 7,
            8, 9, 10, 11, 12, 13, 14, 15
        });

        test_sequence({
            15, 14, 13, 12, 11, 10, 9,
            8, 7, 6, 5, 4, 3, 2, 1
        });

        test_sequence({
            50, 25, 75, 10, 30, 60, 90,
            5, 15, 27, 35, 55, 65, 80, 95,
            1, 2, 3, 4, 6, 7, 8, 9
        });
    }

    // ============================================================
    // Exhaustive permutation testing
    // ============================================================

    static void test_permutations() {
        std::vector<int> values{1, 2, 3, 4, 5, 6, 7};

        do {
            test_sequence(values);
        } while (std::next_permutation(
            values.begin(), values.end()
        ));
    }

    // ============================================================
    // Sorted insertion stress testing
    // ============================================================

    static void test_sorted_insertions() {
        Tree ascending;
        Tree descending;
        std::set<int> ref;

        constexpr int n = 10000;

        for (int i = 0; i < n; ++i) {
            ascending.insert(i);
            descending.insert(n - 1 - i);
            ref.insert(i);
        }

        expect_contents(ascending, ref);
        expect_contents(descending, ref);
    }

    // ============================================================
    // Randomized differential testing
    // ============================================================

    static void test_randomized() {
        Tree t;
        std::set<int> ref;

        std::mt19937 rng(61);

        for (int i = 1; i <= 10000; ++i) {
            int value = int(rng() % 10001) - 5000;

            t.insert(value);
            ref.insert(value);

            if (i <= 100 || i % 100 == 0) {
                expect_contents(t, ref);
            }
        }
    }

    // ============================================================
    // Generic type testing
    // ============================================================

    static void test_string_values() {
        LLRB<std::string> t;

        t.insert("banana");
        t.insert("apple");
        t.insert("cherry");
        t.insert("banana");

        check(t.root_ && !t.root_->is_red,
              "String root color");

        check(t.root_->value == "banana",
              "String root value");

        check(t.root_->left &&
              t.root_->left->value == "apple",
              "String left child");

        check(t.root_->right &&
              t.root_->right->value == "cherry",
              "String right child");

        check(!t.root_->left->is_red &&
              !t.root_->right->is_red,
              "String child colors");

        check(!t.root_->left->left &&
              !t.root_->left->right &&
              !t.root_->right->left &&
              !t.root_->right->right,
              "Unexpected string nodes");
    }
};

// ============================================================
// Main
// ============================================================

int main() {
    try {
        LLRBTest::test_initial_state();
        LLRBTest::test_flip_colors();

        LLRBTest::test_rotate_left();
        LLRBTest::test_rotate_left_simple();

        LLRBTest::test_rotate_right();
        LLRBTest::test_rotate_right_simple();

        LLRBTest::test_basic_insertions();
        LLRBTest::test_duplicates();
        LLRBTest::test_boundary_values();
        LLRBTest::test_upward_propagation();

        LLRBTest::test_permutations();
        LLRBTest::test_sorted_insertions();
        LLRBTest::test_randomized();
        LLRBTest::test_string_values();

        std::cout << "All LLRB tests passed!\n";

    } catch (const std::exception& ex) {
        std::cerr
            << "LLRB TEST FAILED: "
            << ex.what() << '\n';

        return 1;
    }

    return 0;
}