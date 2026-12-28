#include "../include/HashMap.hpp"

#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <unordered_map>

using Map = HashMap<int, std::string>;

static_assert(!std::is_copy_constructible_v<Map>);
static_assert(!std::is_copy_assignable_v<Map>);

void check(bool ok, const char* message) {
    if (!ok) {
        throw std::runtime_error(message);
    }
}

// ============================================================
// Stage 1: Construction and memory management
// ============================================================

void test_initial_state() {
    Map a;
    Map b(8);
    Map c(4, 1.5);

    check(!a.size() && !b.size() && !c.size(),
          "Initial size");

    a.clear();
    a.clear();

    check(a.size() == 0,
          "Clear empty map");

    try {
        Map bad(0);
        check(false, "Accepted zero capacity");
    } catch (const std::invalid_argument&) {}

    for (double x : {
        0.0,
        -1.0,
        std::numeric_limits<double>::infinity(),
        std::numeric_limits<double>::quiet_NaN()
    }) {
        try {
            Map bad(8, x);
            check(false, "Accepted invalid load factor");
        } catch (const std::invalid_argument&) {}
    }
}

// ============================================================
// Stage 2: Basic insertion and lookup
// ============================================================

void test_lookup() {
    Map m;
    const Map& view = m;

    check(!view.get(7) && !view.containsKey(7),
          "Missing key");

    m.put(7, "old");

    check(view.containsKey(7),
          "Inserted key missing");

    check(view.get(7) && *view.get(7) == "old",
          "Wrong value");

    m.put(7, "new");

    check(view.size() == 1,
          "Duplicate increased size");

    check(view.get(7) && *view.get(7) == "new",
          "Update failed");

    m.clear();

    check(!view.size() && !view.get(7),
          "Clear failed");

    m.put(7, "again");

    check(view.get(7) && *view.get(7) == "again",
          "Reuse failed");
}

// ============================================================
// Stage 3: Forced hash collisions
// ============================================================

struct Key {
    int id;

    bool operator==(const Key&) const = default;
};

template <>
struct std::hash<Key> {
    std::size_t operator()(const Key&) const noexcept {
        return 0;
    }
};

void test_collisions() {
    HashMap<Key, int> m(16);

    for (int i = 0; i < 10; ++i) {
        m.put(Key{i}, i);
    }

    m.put(Key{4}, 99);

    check(m.size() == 10,
          "Collision size");

    for (int i = 0; i < 10; ++i) {
        auto p = m.get(Key{i});

        check(p && *p == (i == 4 ? 99 : i),
              "Broken chain");
    }

    check(!m.containsKey(Key{10}) && !m.get(Key{10}),
          "False match");

    m.clear();

    check(!m.size() && !m.containsKey(Key{4}),
          "Chain clear failed");
}

// ============================================================
// Stage 4: Growth and randomized differential testing
// ============================================================

void test_growth() {
    HashMap<std::string, int> m(2, 0.5);

    for (int i = 0; i < 4096; ++i) {
        m.put(std::to_string(i), i);
    }

    check(m.size() == 4096,
          "Size after growth");

    for (int i = 0; i < 4096; ++i) {
        auto p = m.get(std::to_string(i));

        check(p && *p == i,
              "Lost key during growth");
    }
}

void test_randomized() {
    Map m;
    std::unordered_map<int, std::string> ref;

    std::mt19937 rng(61);

    for (int i = 1; i <= 10000; ++i) {
        if (i % 2000 == 0) {
            m.clear();
            ref.clear();
        } else {
            int k = int(rng() % 501) - 250;

            ref[k] = std::to_string(rng());
            m.put(k, ref[k]);
        }

        check(m.size() == ref.size(),
              "Random size mismatch");

        if (i % 100 != 0) {
            continue;
        }

        for (int k = -250; k <= 250; ++k) {
            auto it = ref.find(k);
            auto p = m.get(k);

            check(m.containsKey(k) == (it != ref.end()),
                  "Random containsKey");

            check(it == ref.end() ? !p : p && *p == it->second,
                  "Random get");
        }
    }
}

// ============================================================
// Main
// ============================================================

int main(int argc, char** argv) {
    try {
        int stage = argc > 1 ? std::stoi(argv[1]) : 4;

        check(stage >= 1 && stage <= 4,
              "Stage must be 1-4");

        test_initial_state();

        if (stage >= 2) {
            test_lookup();
        }

        if (stage >= 3) {
            test_collisions();
        }

        if (stage >= 4) {
            test_growth();
            test_randomized();
        }

        std::cout
            << "HashMap tests passed through stage "
            << stage << '\n';

    } catch (const std::exception& ex) {
        std::cerr
            << "HashMap TEST FAILED: "
            << ex.what() << '\n';

        return 1;
    }
}