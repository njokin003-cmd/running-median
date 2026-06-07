# Makefile for the Running Median project
# Requires: g++ with C++17 support

CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -pedantic -Iinclude

DEMO     := running_median_demo
TESTS    := test_running_median

.PHONY: all demo tests run_demo run_tests clean

all: $(DEMO) $(TESTS)

$(DEMO): src/demo.cpp include/running_median.h
	$(CXX) $(CXXFLAGS) -o $@ $<

$(TESTS): tests/test_running_median.cpp include/running_median.h
	$(CXX) $(CXXFLAGS) -o $@ $<

demo: $(DEMO)
run_demo: demo
	./$(DEMO)

tests: $(TESTS)
run_tests: tests
	./$(TESTS)

clean:
	rm -f $(DEMO) $(TESTS)
