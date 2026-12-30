#include "../include/MinHeap.hpp"

#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using Heap = MinHeap<int>;
using Reference = std::priority_queue<
    int,
    std::vector<int>,
    std::greater<int>
>;

void check(bool ok, const char* message) {
    if (!ok) {
        throw std::runtime_error(message);
    }
}

struct MinHeapTest {

    // ============================================================
    // Heap invariant validation
    // ============================================================

    static void validate(const Heap& h) {
        check(!h.data_.empty(),
              "Missing index zero");

        check(h.data_.size() == h.size() + 1,
              "Heap size mismatch");

        for (std::size_t i = 2; i <= h.size(); ++i) {
            check(h.data_[i / 2] <= h.data_[i],
                  "Min-heap property violated");
        }

        if (h.size()) {
            check(h.get_smallest() == h.data_[1],
                  "Incorrect minimum position");
        }
    }

    static void expect_contents(const Heap& h,
                                std::vector<int> expected) {
        validate(h);

        std::vector<int> actual(
            h.data_.begin() + 1,
            h.data_.end()
        );

        std::sort(actual.begin(), actual.end());
        std::sort(expected.begin(), expected.end());

        check(actual == expected,
              "Heap contents mismatch");
    }

    // ============================================================
    // Construction and empty heap
    // ============================================================

    static void test_initial_state() {
        Heap h;

        check(h.size() == 0,
              "Initial size");

        check(h.data_.size() == 1,
              "Incorrect initial storage");

        validate(h);
    }

    static void test_empty_heap() {
        Heap h;

        try {
            h.get_smallest();
            check(false, "Accepted empty get_smallest");
        } catch (const std::out_of_range&) {}

        try {
            h.remove_smallest();
            check(false, "Accepted empty remove_smallest");
        } catch (const std::out_of_range&) {}

        check(h.size() == 0,
              "Empty operation changed size");
    }

    // ============================================================
    // Swim
    // ============================================================

    static void test_swim_root() {
        Heap h;

        h.data_ = {0, 10};

        h.swim(1);

        expect_contents(h, {10});
    }

    static void test_swim_no_change() {
        Heap h;

        h.data_ = {0, 1, 3, 5, 7, 9};

        auto before = h.data_;

        h.swim(5);

        check(h.data_ == before,
              "Unnecessary swim");

        validate(h);
    }

    static void test_swim_left_child() {
        Heap h;

        h.data_ = {0, 10, 5};

        h.swim(2);

        check(h.data_ == std::vector<int>{0, 5, 10},
              "Left child swim failed");

        validate(h);
    }

    static void test_swim_right_child() {
        Heap h;

        h.data_ = {0, 10, 20, 5};

        h.swim(3);

        check(h.data_ == std::vector<int>{0, 5, 20, 10},
              "Right child swim failed");

        validate(h);
    }

    static void test_swim_multiple_levels() {
        Heap h;

        h.data_ = {
            0, 10, 20, 30, 40, 50, 60, 70, 1
        };

        h.swim(8);

        check(h.data_ == std::vector<int>{
            0, 1, 10, 30, 20, 50, 60, 70, 40
        }, "Multiple-level swim failed");

        validate(h);
    }

    static void test_swim_partial() {
        Heap h;

        h.data_ = {0, 1, 10, 20, 30, 5};

        h.swim(5);

        check(h.data_ == std::vector<int>{
            0, 1, 5, 20, 30, 10
        }, "Partial swim failed");

        validate(h);
    }

    // ============================================================
    // Sink
    // ============================================================

    static void test_sink_leaf() {
        Heap h;

        h.data_ = {0, 1, 2, 3};

        auto before = h.data_;

        h.sink(3);

        check(h.data_ == before,
              "Sink changed leaf node");

        validate(h);
    }

    static void test_sink_no_change() {
        Heap h;

        h.data_ = {0, 1, 3, 5, 7, 9};

        auto before = h.data_;

        h.sink(1);

        check(h.data_ == before,
              "Unnecessary sink");

        validate(h);
    }

    static void test_sink_only_left_child() {
        Heap h;

        h.data_ = {0, 10, 5};

        h.sink(1);

        check(h.data_ == std::vector<int>{0, 5, 10},
              "Sink with only left child failed");

        validate(h);
    }

    static void test_sink_smaller_left() {
        Heap h;

        h.data_ = {0, 10, 3, 5};

        h.sink(1);

        check(h.data_ == std::vector<int>{0, 3, 10, 5},
              "Failed to select smaller left child");

        validate(h);
    }

    static void test_sink_smaller_right() {
        Heap h;

        h.data_ = {0, 10, 5, 3};

        h.sink(1);

        check(h.data_ == std::vector<int>{0, 3, 5, 10},
              "Failed to select smaller right child");

        validate(h);
    }

    static void test_sink_equal_children() {
        Heap h;

        h.data_ = {0, 10, 5, 5};

        h.sink(1);

        expect_contents(h, {5, 5, 10});
    }

    static void test_sink_multiple_levels() {
        Heap h;

        h.data_ = {
            0, 100, 2, 3, 4, 5, 6, 7, 8, 9
        };

        h.sink(1);

        check(h.data_ == std::vector<int>{
            0, 2, 4, 3, 8, 5, 6, 7, 100, 9
        }, "Multiple-level sink failed");

        validate(h);
    }

    static void test_sink_partial() {
        Heap h;

        h.data_ = {0, 5, 2, 8, 10, 12};

        h.sink(1);

        check(h.data_ == std::vector<int>{
            0, 2, 5, 8, 10, 12
        }, "Partial sink failed");

        validate(h);
    }

    // ============================================================
    // Basic insertion and removal
    // ============================================================

    static void test_single_element() {
        Heap h;

        h.add(42);

        check(h.size() == 1,
              "Single insertion size");

        check(h.get_smallest() == 42,
              "Single insertion minimum");

        check(h.remove_smallest() == 42,
              "Single removal value");

        check(h.size() == 0,
              "Single removal size");

        validate(h);
    }

    static void test_basic_operations() {
        Heap h;

        h.add(10);
        h.add(5);
        h.add(20);
        h.add(3);
        h.add(7);

        expect_contents(h, {10, 5, 20, 3, 7});

        check(h.remove_smallest() == 3,
              "First removal");

        check(h.get_smallest() == 5,
              "Minimum after removal");

        h.add(1);

        check(h.remove_smallest() == 1,
              "Insertion after removal");

        expect_contents(h, {5, 7, 10, 20});
    }

    static void test_reuse() {
        Heap h;

        for (int round = 0; round < 100; ++round) {
            h.add(30);
            h.add(10);
            h.add(20);

            check(h.remove_smallest() == 10,
                  "Reuse first removal");

            check(h.remove_smallest() == 20,
                  "Reuse second removal");

            check(h.remove_smallest() == 30,
                  "Reuse third removal");

            check(h.size() == 0,
                  "Reuse empty size");
        }
    }

    // ============================================================
    // Insertion and extraction sequences
    // ============================================================

    static void test_sequence(std::vector<int> values) {
        Heap h;

        for (int value : values) {
            h.add(value);
            validate(h);
        }

        expect_contents(h, values);

        std::sort(values.begin(), values.end());

        for (int value : values) {
            check(h.get_smallest() == value,
                  "Incorrect minimum");

            check(h.remove_smallest() == value,
                  "Incorrect extraction order");

            validate(h);
        }

        check(h.size() == 0,
              "Heap not empty after extraction");
    }

    static void test_duplicates() {
        test_sequence({5, 5, 5, 5, 5});

        test_sequence({
            1, 2, 1, 3, 2, 1, 4,
            3, 5, 5, 2, 3, 1
        });
    }

    static void test_boundary_values() {
        int min = std::numeric_limits<int>::min();
        int max = std::numeric_limits<int>::max();

        test_sequence({
            min, max, 0, -1, 1,
            min + 1, max - 1,
            min, max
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
    // Growth and stress testing
    // ============================================================

    static void test_growth() {
        Heap ascending;
        Heap descending;

        constexpr int n = 100000;

        for (int i = 0; i < n; ++i) {
            ascending.add(i);
            descending.add(n - 1 - i);
        }

        validate(ascending);
        validate(descending);

        for (int i = 0; i < n; ++i) {
            check(ascending.remove_smallest() == i,
                  "Ascending extraction failed");

            check(descending.remove_smallest() == i,
                  "Descending extraction failed");
        }

        check(!ascending.size() && !descending.size(),
              "Stress test final size");
    }

    // ============================================================
    // Randomized differential testing
    // ============================================================

    static void test_randomized() {
        Heap h;
        Reference ref;

        std::mt19937 rng(61);

        for (int i = 1; i <= 100000; ++i) {
            if (ref.empty() || rng() % 100 < 55) {
                int value = int(rng() % 10001) - 5000;

                h.add(value);
                ref.push(value);
            } else {
                int expected = ref.top();
                ref.pop();

                check(h.remove_smallest() == expected,
                      "Random extraction mismatch");
            }

            check(h.size() == ref.size(),
                  "Random size mismatch");

            if (!ref.empty()) {
                check(h.get_smallest() == ref.top(),
                      "Random minimum mismatch");
            }

            if (i % 100 == 0) {
                validate(h);
            }
        }

        while (!ref.empty()) {
            check(h.remove_smallest() == ref.top(),
                  "Final extraction mismatch");

            ref.pop();
        }

        check(h.size() == 0,
              "Random test final size");
    }

    // ============================================================
    // Generic type testing
    // ============================================================

    static void test_string_values() {
        MinHeap<std::string> h;

        h.add("banana");
        h.add("cherry");
        h.add("apple");
        h.add("orange");
        h.add("apple");

        check(h.remove_smallest() == "apple",
              "String first minimum");

        check(h.remove_smallest() == "apple",
              "String duplicate minimum");

        check(h.remove_smallest() == "banana",
              "String third minimum");

        check(h.remove_smallest() == "cherry",
              "String fourth minimum");

        check(h.remove_smallest() == "orange",
              "String final minimum");

        check(h.size() == 0,
              "String final size");
    }
};

// ============================================================
// Main
// ============================================================

int main() {
    try {
        MinHeapTest::test_initial_state();
        MinHeapTest::test_empty_heap();

        MinHeapTest::test_swim_root();
        MinHeapTest::test_swim_no_change();
        MinHeapTest::test_swim_left_child();
        MinHeapTest::test_swim_right_child();
        MinHeapTest::test_swim_multiple_levels();
        MinHeapTest::test_swim_partial();

        MinHeapTest::test_sink_leaf();
        MinHeapTest::test_sink_no_change();
        MinHeapTest::test_sink_only_left_child();
        MinHeapTest::test_sink_smaller_left();
        MinHeapTest::test_sink_smaller_right();
        MinHeapTest::test_sink_equal_children();
        MinHeapTest::test_sink_multiple_levels();
        MinHeapTest::test_sink_partial();

        MinHeapTest::test_single_element();
        MinHeapTest::test_basic_operations();
        MinHeapTest::test_reuse();

        MinHeapTest::test_duplicates();
        MinHeapTest::test_boundary_values();
        MinHeapTest::test_permutations();

        MinHeapTest::test_growth();
        MinHeapTest::test_randomized();
        MinHeapTest::test_string_values();

        std::cout << "All MinHeap tests passed!\n";

    } catch (const std::exception& ex) {
        std::cerr
            << "MinHeap TEST FAILED: "
            << ex.what() << '\n';

        return 1;
    }

    return 0;
}