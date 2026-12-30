CXX := g++

CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -g
SANFLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer
BENCHFLAGS := -std=c++20 -O3 -DNDEBUG
DEPFLAGS := -MMD -MP

BUILD_DIR := build
TEST_DIR := tests
INCLUDE_DIR := include
SAN_DIR := $(BUILD_DIR)/sanitize

# ============================================================
# Automatic test discovery
# ============================================================

TEST_SRCS := $(sort $(shell find $(TEST_DIR) -type f -name 'test_*.cpp'))

TEST_BINS := $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/%,$(TEST_SRCS))

SAN_BINS := $(patsubst $(TEST_DIR)/%.cpp,$(SAN_DIR)/%,$(TEST_SRCS))

TEST_DEPS := $(addsuffix .d,$(TEST_BINS))
SAN_DEPS := $(addsuffix .d,$(SAN_BINS))

UNIONFIND_BENCH := $(BUILD_DIR)/test_UnionFind_bench

.PHONY: all test sanitize bench clean list

# ============================================================
# Build
# ============================================================

all: $(TEST_BINS)

$(BUILD_DIR)/%: $(TEST_DIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -MF $@.d -MT $@ $< -o $@

# ============================================================
# Sanitizer build
# ============================================================

$(SAN_DIR)/%: $(TEST_DIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(SANFLAGS) $(DEPFLAGS) -MF $@.d -MT $@ $< -o $@

# ============================================================
# Run all tests
# ============================================================

test: all
	@set -e; \
	for test in $(TEST_BINS); do \
		echo "Running $$test"; \
		./$$test; \
	done

# ============================================================
# Run all sanitizer tests
# ============================================================

sanitize: $(SAN_BINS)
	@set -e; \
	for test in $(SAN_BINS); do \
		echo "Running $$test"; \
		./$$test; \
	done

# ============================================================
# Benchmark
# ============================================================

$(UNIONFIND_BENCH): $(TEST_DIR)/test_UnionFind.cpp
	@mkdir -p $(@D)
	$(CXX) $(BENCHFLAGS) $(DEPFLAGS) -MF $@.d -MT $@ $< -o $@

bench: $(UNIONFIND_BENCH)
	./$(UNIONFIND_BENCH)

# ============================================================
# Utilities
# ============================================================

list:
	@printf '%s\n' $(TEST_SRCS)

clean:
	rm -rf $(BUILD_DIR)

# ============================================================
# Automatic header dependencies
# ============================================================

-include $(TEST_DEPS)
-include $(SAN_DEPS)
-include $(UNIONFIND_BENCH).d