CXX      ?= c++
CXXFLAGS ?= -std=c++20 -O2 -Wall -Wextra -pedantic
DAY      ?= 01

IN       ?= input

BUILD := build/day$(DAY)

.PHONY: run test clean

# make run              -> day01/input.txt
# make run IN=example   -> day01/example.txt
run: $(BUILD)/main
	./$(BUILD)/main day$(DAY)/$(IN).txt

test: $(BUILD)/test
	./$(BUILD)/test

$(BUILD)/%: day$(DAY)/%.cpp day$(DAY)/solution.hpp
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -rf build
