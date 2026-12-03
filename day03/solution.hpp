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
    auto [grid, trees] = parse(input);

    int rows = grid.size();
    int cols = grid.at(0).size(); // assuming grid nonempty
    
    auto square_count = [grid, rows, cols](int r, int c, int size) {
        int count = 0;
        for (int i = 0; i < size; ++i) {
            std::vector<std::pair<int, int>> corners = {
                {r, c}, {r, c + size},
                {r + size, c}, {r + size, c + size}
            };
    
            for (auto [r, c] : corners) {
                if (!(r >= 0 && r < cols && c >= 0 && c < rows)) return false;
                if (grid.at(r).at(c) != 1) return false;
            }
        }

        return count;
    };
    
    int64_t count = 0;
    for (auto [r, c] : trees) {
        // int tree_cnt = 0;
        int max_size = std::min(rows - 1 - c, cols - 1 - r);
        for (int size = 1; size <= max_size; ++size) { // BUG!!! size >= 1
            count += is_square(r, c, size);
        }
        // std::cout << "tree: " << "(" << r << ", " << c << ")" << " " << tree_cnt << "\n";
    }

    return count;
}

}  // namespace day03
