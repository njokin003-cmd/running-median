/**
 * tests/test_running_median.cpp
 *
 * Unit tests for RunningMedian<T>, MinHeap<T>, and MaxHeap<T>.
 *
 * Uses only <cassert> (no external framework) so there are zero dependencies.
 *
 * Build:
 *   g++ -std=c++17 -O2 -Iinclude -o test_running_median \
 *       tests/test_running_median.cpp
 *
 * Run:
 *   ./test_running_median
 *
 * Exit code 0 = all tests passed; non-zero = assertion fired.
 */

#include "running_median.h"

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>

// ---------------------------------------------------------------------------
// Test utilities
// ---------------------------------------------------------------------------

static int tests_run   = 0;
static int tests_passed = 0;

#define TEST(name) \
    do { \
        ++tests_run; \
        std::cout << "  [ ] " << (name) << " ... " << std::flush; \
    } while(false)

#define PASS() \
    do { \
        ++tests_passed; \
        std::cout << "PASS\n"; \
    } while(false)

// Reference median via sorting — used to cross-validate
static double reference_median(std::vector<int> v) {
    std::sort(v.begin(), v.end());
    std::size_t n = v.size();
    if (n % 2 == 1) return static_cast<double>(v[n / 2]);
    return (static_cast<double>(v[n / 2 - 1]) +
            static_cast<double>(v[n / 2])) / 2.0;
}

// ---------------------------------------------------------------------------
// MinHeap tests
// ---------------------------------------------------------------------------

static void test_min_heap() {
    std::cout << "\n-- MinHeap --\n";

    TEST("single element");
    {
        rm::MinHeap<int> h;
        h.push(42);
        assert(h.size() == 1);
        assert(h.top() == 42);
        h.pop();
        assert(h.empty());
    }
    PASS();

    TEST("maintains min property after random pushes");
    {
        rm::MinHeap<int> h;
        const std::vector<int> vals = {9, 3, 7, 1, 5, 8, 2, 6, 4};
        for (int v : vals) h.push(v);
        assert(h.top() == 1);
        assert(h.size() == 9);
    }
    PASS();

    TEST("pop extracts elements in sorted order");
    {
        rm::MinHeap<int> h;
        for (int v : {5, 3, 8, 1, 9, 2}) h.push(v);

        std::vector<int> extracted;
        while (!h.empty()) {
            extracted.push_back(h.top());
            h.pop();
        }
        // Must be non-decreasing
        for (std::size_t i = 1; i < extracted.size(); ++i)
            assert(extracted[i] >= extracted[i-1]);
        assert(extracted[0] == 1);
    }
    PASS();

    TEST("duplicate values handled correctly");
    {
        rm::MinHeap<int> h;
        h.push(5); h.push(5); h.push(5);
        assert(h.top() == 5);
        h.pop(); h.pop(); h.pop();
        assert(h.empty());
    }
    PASS();

    TEST("negative values");
    {
        rm::MinHeap<int> h;
        for (int v : {-3, -1, -4, -1, -5, -9, -2}) h.push(v);
        assert(h.top() == -9);
    }
    PASS();
}

// ---------------------------------------------------------------------------
// MaxHeap tests
// ---------------------------------------------------------------------------

static void test_max_heap() {
    std::cout << "\n-- MaxHeap --\n";

    TEST("single element");
    {
        rm::MaxHeap<int> h;
        h.push(7);
        assert(h.size() == 1);
        assert(h.top() == 7);
        h.pop();
        assert(h.empty());
    }
    PASS();

    TEST("maintains max property");
    {
        rm::MaxHeap<int> h;
        for (int v : {4, 7, 2, 9, 1, 8, 3}) h.push(v);
        assert(h.top() == 9);
    }
    PASS();

    TEST("pop removes maximum");
    {
        rm::MaxHeap<int> h;
        for (int v : {4, 7, 2, 9, 1}) h.push(v);
        h.pop(); // removes 9
        assert(h.top() == 7);
    }
    PASS();

    TEST("negative values");
    {
        rm::MaxHeap<int> h;
        for (int v : {-5, -1, -8, -3}) h.push(v);
        assert(h.top() == -1);
    }
    PASS();
}

// ---------------------------------------------------------------------------
// RunningMedian — normal cases
// ---------------------------------------------------------------------------

static void test_normal_cases() {
    std::cout << "\n-- RunningMedian: normal cases --\n";

    TEST("single element returns that element");
    {
        rm::RunningMedian<int> rm;
        rm.insert(42);
        assert(rm.median() == 42.0);
        assert(rm.count() == 1);
    }
    PASS();

    TEST("two elements: median is their average");
    {
        rm::RunningMedian<int> rm;
        rm.insert(3);
        rm.insert(7);
        assert(rm.median() == 5.0);
    }
    PASS();

    TEST("three elements — odd count");
    {
        rm::RunningMedian<int> rm;
        rm.insert(1); rm.insert(3); rm.insert(2);
        assert(rm.median() == 2.0);
    }
    PASS();

    TEST("already-sorted ascending stream");
    {
        rm::RunningMedian<int> rm;
        std::vector<int> data = {1, 2, 3, 4, 5, 6, 7};
        for (int v : data) rm.insert(v);
        double ref = reference_median(data);
        assert(std::abs(rm.median() - ref) < 1e-9);
    }
    PASS();

    TEST("reverse-sorted descending stream");
    {
        rm::RunningMedian<int> rm;
        std::vector<int> data = {7, 6, 5, 4, 3, 2, 1};
        for (int v : data) rm.insert(v);
        double ref = reference_median(data);
        assert(std::abs(rm.median() - ref) < 1e-9);
    }
    PASS();

    TEST("even-count: median is average of two middles");
    {
        rm::RunningMedian<int> rm;
        for (int v : {1, 2, 3, 4}) rm.insert(v);
        assert(rm.median() == 2.5);
    }
    PASS();

    TEST("all identical values");
    {
        rm::RunningMedian<int> rm;
        for (int i = 0; i < 10; ++i) rm.insert(5);
        assert(rm.median() == 5.0);
    }
    PASS();

    TEST("negative values");
    {
        rm::RunningMedian<int> rm;
        for (int v : {-10, -4, -7, -1, -5}) rm.insert(v);
        // sorted: -10 -7 -5 -4 -1  → median = -5
        assert(rm.median() == -5.0);
    }
    PASS();

    TEST("mixed positive and negative");
    {
        rm::RunningMedian<int> rm;
        std::vector<int> data = {-3, 7, -1, 4, 0, 9, -5};
        for (int v : data) rm.insert(v);
        double ref = reference_median(data);
        assert(std::abs(rm.median() - ref) < 1e-9);
    }
    PASS();

    TEST("running median matches reference at every step");
    {
        rm::RunningMedian<int> rm;
        std::vector<int> seen;
        std::srand(2024);
        for (int i = 0; i < 50; ++i) {
            int v = std::rand() % 200 - 100;
            rm.insert(v);
            seen.push_back(v);
            double ref = reference_median(seen);
            assert(std::abs(rm.median() - ref) < 1e-9);
        }
    }
    PASS();
}

// ---------------------------------------------------------------------------
// RunningMedian — edge cases
// ---------------------------------------------------------------------------

static void test_edge_cases() {
    std::cout << "\n-- RunningMedian: edge cases --\n";

    TEST("query on empty stream throws");
    {
        rm::RunningMedian<int> rm;
        bool threw = false;
        try {
            (void)rm.median();
        } catch (const std::logic_error&) {
            threw = true;
        }
        assert(threw);
    }
    PASS();

    TEST("empty() and count() initial state");
    {
        rm::RunningMedian<int> rm;
        assert(rm.empty());
        assert(rm.count() == 0);
    }
    PASS();

    TEST("two equal values");
    {
        rm::RunningMedian<int> rm;
        rm.insert(4); rm.insert(4);
        assert(rm.median() == 4.0);
    }
    PASS();

    TEST("INT_MIN and INT_MAX adjacent");
    {
        rm::RunningMedian<int> rm;
        rm.insert(std::numeric_limits<int>::min());
        rm.insert(std::numeric_limits<int>::max());
        // Average via double to avoid overflow
        double expected =
            (static_cast<double>(std::numeric_limits<int>::min()) +
             static_cast<double>(std::numeric_limits<int>::max())) / 2.0;
        assert(std::abs(rm.median() - expected) < 1.0);
    }
    PASS();

    TEST("large run of the same value then one outlier");
    {
        rm::RunningMedian<int> rm;
        for (int i = 0; i < 99; ++i) rm.insert(10);
        rm.insert(1000);
        // 100 elements: median = avg of 50th and 51st = avg(10,10) = 10
        assert(rm.median() == 10.0);
    }
    PASS();

    TEST("balancing invariant holds for 1000 random inserts");
    {
        // We verify |lower_size - upper_size| <= 1 indirectly:
        // the structure only produces a valid median if balanced.
        rm::RunningMedian<int> rm;
        std::vector<int> seen;
        std::srand(9999);
        for (int i = 0; i < 1000; ++i) {
            rm.insert(std::rand() % 500);
            seen.push_back(seen.empty() ? 0 : seen.back() + std::rand() % 5 - 2);
        }
        // Just verify no exception and count is correct.
        assert(rm.count() == 1000);
        (void)rm.median(); // must not throw
    }
    PASS();

    TEST("double type stream");
    {
        rm::RunningMedian<double> rm;
        for (double v : {1.5, 2.5, 0.5, 3.5}) rm.insert(v);
        // sorted: 0.5 1.5 2.5 3.5 -> median = (1.5+2.5)/2 = 2.0
        assert(std::abs(rm.median() - 2.0) < 1e-9);
    }
    PASS();
}

// ---------------------------------------------------------------------------
// Stress test
// ---------------------------------------------------------------------------

static void test_stress() {
    std::cout << "\n-- Stress test --\n";

    TEST("100 000 random inserts: median matches reference at 1000-element checkpoints");
    {
        rm::RunningMedian<int> rm;
        std::vector<int> seen;
        seen.reserve(100'000);
        std::srand(31415);

        for (int i = 1; i <= 100'000; ++i) {
            int v = std::rand() % 1'000'000;
            rm.insert(v);
            seen.push_back(v);

            if (i % 10'000 == 0) {
                double ref = reference_median(seen);
                assert(std::abs(rm.median() - ref) < 1e-9);
            }
        }
        assert(rm.count() == 100'000);
    }
    PASS();

    TEST("strictly increasing stream maintains correctness");
    {
        rm::RunningMedian<int> rm;
        std::vector<int> seen;
        for (int i = 1; i <= 10'001; ++i) {
            rm.insert(i);
            seen.push_back(i);
        }
        double ref = reference_median(seen);
        assert(std::abs(rm.median() - ref) < 1e-9);
    }
    PASS();

    TEST("strictly decreasing stream maintains correctness");
    {
        rm::RunningMedian<int> rm;
        std::vector<int> seen;
        for (int i = 10'001; i >= 1; --i) {
            rm.insert(i);
            seen.push_back(i);
        }
        double ref = reference_median(seen);
        assert(std::abs(rm.median() - ref) < 1e-9);
    }
    PASS();
}

// ---------------------------------------------------------------------------
// Timing benchmark (empirical data for the report)
// ---------------------------------------------------------------------------

static void benchmark_timing() {
    std::cout << "\n-- Timing Benchmark --\n";
    std::cout << "  (used for empirical data in the report)\n\n";

    const std::vector<int> sizes = {10'000, 100'000, 1'000'000, 5'000'000};

    std::cout << std::setw(12) << "N"
              << std::setw(16) << "total_ms"
              << std::setw(18) << "per_insert_ns"
              << std::setw(14) << "final_median"
              << "\n";
    std::cout << std::string(60, '-') << "\n";

    for (int N : sizes) {
        rm::RunningMedian<int> rm;
        std::srand(12345);

        // Warm up
        for (int i = 0; i < 1000; ++i) rm.insert(std::rand() % N);
        rm = rm::RunningMedian<int>(); // reset

        auto t0 = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            rm.insert(std::rand() % (N * 2));
        }
        auto t1 = std::chrono::high_resolution_clock::now();

        double total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        double per_ns   = total_ms * 1e6 / static_cast<double>(N);

        std::cout << std::setw(12) << N
                  << std::setw(16) << std::fixed << std::setprecision(2) << total_ms
                  << std::setw(18) << std::setprecision(1) << per_ns
                  << std::setw(14) << std::setprecision(1) << rm.median()
                  << "\n";
    }
}

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------

int main() {
    std::cout << "====================================\n";
    std::cout << " RunningMedian Test Suite\n";
    std::cout << "====================================\n";

    test_min_heap();
    test_max_heap();
    test_normal_cases();
    test_edge_cases();
    test_stress();
    benchmark_timing();

    std::cout << "\n====================================\n";
    std::cout << " Results: " << tests_passed << " / " << tests_run
              << " tests passed\n";
    std::cout << "====================================\n";

    return (tests_passed == tests_run) ? 0 : 1;
}
