#pragma once

#include <cstdint>
#include <sstream>
#include <string>
#include <vector>

namespace day03 {

inline std::vector<std::string> parse(const std::string& input) {
    std::vector<std::string> grid;
    std::istringstream in(input);
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) grid.push_back(line);
    }
    return grid;
}

// Count grid-aligned squares with '#' at all four corners.
inline int64_t part1(const std::string& input) {
    auto grid = parse(input);
    (void)grid;
    // TODO
    return 0;
}

inline int64_t part2(const std::string& input) {
    auto grid = parse(input);
    (void)grid;
    // TODO: unlocks after part 1
    return 0;
}

}  // namespace day03
