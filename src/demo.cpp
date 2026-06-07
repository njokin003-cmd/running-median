/**
 * demo.cpp
 *
 * Command-line demonstration of RunningMedian<int> and RunningMedian<double>.
 *
 * Usage:
 *   ./running_median_demo                 — runs built-in demo sequences
 *   ./running_median_demo interactive     — reads integers from stdin
 *   ./running_median_demo random <N>      — inserts N random integers and
 *                                           prints every 10th running median
 *
 * Build:
 *   g++ -std=c++17 -O2 -Iinclude -o running_median_demo src/demo.cpp
 */

#include "running_median.h"

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static void print_header(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

static void print_row(int step, int value, double median, std::size_t count) {
    std::cout << std::setw(4) << step
              << "  value=" << std::setw(6) << value
              << "  n=" << std::setw(4) << count
              << "  median=" << std::fixed << std::setprecision(1) << median
              << "\n";
}

static void demo_small_sequence() {
    print_header("Small sequence: [5, 3, 8, 1, 9, 2, 7]");

    rm::RunningMedian<int> rm;
    const std::vector<int> stream = {5, 3, 8, 1, 9, 2, 7};

    std::cout << "step  value    n   median\n";
    std::cout << "----  -----  ---  ------\n";

    for (int i = 0; i < static_cast<int>(stream.size()); ++i) {
        rm.insert(stream[i]);
        print_row(i + 1, stream[i], rm.median(), rm.count());
    }

    std::vector<int> sorted_stream = stream;
    std::sort(sorted_stream.begin(), sorted_stream.end());
    double expected = static_cast<double>(sorted_stream[stream.size() / 2]);
    std::cout << "\nExpected final median (sorted check): " << expected << "\n";
}

static void demo_stock_prices() {
    print_header("Simulated stock price stream (50 ticks)");

    rm::RunningMedian<double> rm;
    std::srand(42);
    double price = 100.0;

    std::cout << "tick  price    n   median\n";
    std::cout << "----  -----  ---  ------\n";

    for (int tick = 1; tick <= 50; ++tick) {
        double delta = (static_cast<double>(std::rand()) /
                        static_cast<double>(RAND_MAX) - 0.5) * 4.0;
        price += delta;
        rm.insert(price);

        std::cout << std::setw(4) << tick
                  << "  " << std::fixed << std::setprecision(2)
                  << std::setw(7) << price
                  << "  n=" << std::setw(3) << rm.count()
                  << "  median=" << std::setw(8) << rm.median()
                  << "\n";
    }
}

static void demo_interactive() {
    print_header("Interactive mode — enter integers (Ctrl-D / Ctrl-Z to finish)");

    rm::RunningMedian<int> rm;
    int value = 0;
    int step = 0;

    std::cout << "step  value    n   median\n";
    std::cout << "----  -----  ---  ------\n";

    while (std::cin >> value) {
        rm.insert(value);
        ++step;
        print_row(step, value, rm.median(), rm.count());
    }

    if (rm.empty()) {
        std::cout << "(no values entered)\n";
    } else {
        std::cout << "\nFinal median: " << rm.median() << "\n";
    }
}

static void demo_random(int n) {
    print_header("Random stream of " + std::to_string(n) + " integers");

    rm::RunningMedian<int> rm;
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    int step = n / 10 > 0 ? n / 10 : 1;
    for (int i = 1; i <= n; ++i) {
        int v = std::rand() % 10000;
        rm.insert(v);
        if (i % step == 0 || i == n) {
            std::cout << "  after " << std::setw(7) << i
                      << " insertions -> median = "
                      << std::fixed << std::setprecision(1) << rm.median()
                      << "\n";
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        demo_small_sequence();
        demo_stock_prices();
        return 0;
    }

    std::string mode(argv[1]);

    if (mode == "interactive") {
        demo_interactive();
    } else if (mode == "random" && argc >= 3) {
        int n = std::atoi(argv[2]);
        if (n <= 0) {
            std::cerr << "N must be a positive integer.\n";
            return 1;
        }
        demo_random(n);
    } else {
        std::cerr << "Usage:\n"
                  << "  " << argv[0] << "                  # built-in demos\n"
                  << "  " << argv[0] << " interactive      # read from stdin\n"
                  << "  " << argv[0] << " random <N>       # N random integers\n";
        return 1;
    }
    return 0;
}
