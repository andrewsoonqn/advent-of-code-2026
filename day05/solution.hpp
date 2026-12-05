#pragma once

#include <cstdint>
#include <sstream>
#include <string>
#include <vector>

namespace day05 {

// Parses "[9] [*9] [/2] [1->9] [oct] [bksp]" into {"9", "*9", "/2", "1->9", "oct", "bksp"}.
inline std::vector<std::string> parse(const std::string& input) {
    std::vector<std::string> buttons;
    std::istringstream in(input);
    std::string tok;
    while (in >> tok) {
        if (tok.size() >= 2 && tok.front() == '[' && tok.back() == ']') {
            tok = tok.substr(1, tok.size() - 2);
        }
        buttons.push_back(tok);
    }
    return buttons;
}

// Sum of all distinct numbers reachable in at most 3 button presses.
inline int64_t part1(const std::string& input) {
    auto buttons = parse(input);
    (void)buttons;
    // TODO
    return 0;
}

inline int64_t part2(const std::string& input) {
    auto buttons = parse(input);
    (void)buttons;
    // TODO: unlocks after part 1
    return 0;
}

}  // namespace day05
