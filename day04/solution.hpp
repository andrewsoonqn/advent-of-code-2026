#pragma once

#include <cstdint>
#include <sstream>
#include <string>
#include <vector>

namespace day04 {

inline std::vector<std::string> parse(const std::string& input) {
    std::vector<std::string> barcodes;
    std::istringstream in(input);
    std::string line;
    while (in >> line) barcodes.push_back(line);
    return barcodes;
}

// Total minimum instructions required to reprint all barcodes.
inline int64_t part1(const std::string& input) {
    auto barcodes = parse(input);
    (void)barcodes;
    // TODO
    return 0;
}

inline int64_t part2(const std::string& input) {
    auto barcodes = parse(input);
    (void)barcodes;
    // TODO: unlocks after part 1
    return 0;
}

}  // namespace day04
