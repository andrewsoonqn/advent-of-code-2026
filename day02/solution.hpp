#pragma once

#include <cstdint>
#include <sstream>
#include <string>

namespace day02 {

inline std::string parse(const std::string& input) {
    std::string program;
    std::istringstream in(input);
    char c;
    while (in >> c) program.push_back(c);
    return program;
}

// Total distance traveled starting at red ('r').
inline int64_t part1(const std::string& input) {
    auto program = parse(input);
    (void)program;
    // TODO
    return 0;
}

inline int64_t part2(const std::string& input) {
    auto program = parse(input);
    (void)program;
    // TODO: unlocks after part 1
    return 0;
}

}  // namespace day02
