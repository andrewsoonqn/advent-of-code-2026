#pragma once

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace day03 {

inline std::pair<
        std::vector<std::vector<int>>,
        std::set<std::pair<int, int>>> parse(const std::string& input) {
    std::vector<std::vector<int>> grid;
    std::set<std::pair<int, int>> trees;

    std::istringstream in(input);
    std::string line;

    int r = 0;
    int c = 0;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();

        auto row = std::vector<int>();
        for (char ch : line) {
            if (ch == '#') {
                row.push_back(1);
                trees.insert({r, c});
            } else {
                row.push_back(0);
            }

            ++c;
        }
        grid.push_back(row);

        ++r;
        c = 0;
    }

    // std::cout << "\n";
    // for (auto row : grid) {
    //     for (auto i : row) {
    //         std::cout << i;
    //     }
    //     std::cout << "\n";
    // }

    // for (auto tree : trees) {
    //     std::cout << tree.first << "," << tree.second << "\n";
    // }
    return {grid, trees};
}

/* plan:
 * - a few methods come to mind:
 *   1. go through each tree, update "starts" upwards and leftwards
 *   2. go through each tree, check downwards and rightwards (much simpler)
 *   3. go through sizes, i = 1, 2, 3, ..., m where m = min(cols, rows),
 *      and check trees iterating through to cols - i, rows - i
 * - all three seem to be O(T * m), where T is the number of trees
 *   - not sure of a tighter bound
 *   - not sure of a strict bound
 * - 3 and 2 are the same thing, diff is loop by tree or by size
 *
 * algo (approach 2):
 * - define bool is_square(r, c, size, trees). is there such sized square starting at r, c
 *   - returns false if no square including (r, c) not a tree, or invalid bounds / size
 *   - corners = {(r, c)}
 *   - for corner in corners
 *     - in bounds?
 *     - there is a tree?
 *   - this takes O(1) time
 *
 * - trees <- {(r, c)}
 * - for (r, c) in trees: // O(T) loops
 *   - for size in 1..min(rows-1-c, cols-1-r): // ## is a length 1 side
 *       - is_square(r, c, size, trees)  // each tree O(m) checks
 */
// Count grid-aligned squares with '#' at all four corners.
inline int64_t part1(const std::string& input) {
    auto [grid, trees] = parse(input);

    int rows = grid.size();
    int cols = grid.at(0).size(); // assuming grid nonempty

    auto is_square = [grid, rows, cols](int r, int c, int size) {
        std::vector<std::pair<int, int>> corners = {
            {r, c}, {r, c + size},
            {r + size, c}, {r + size, c + size}
        };

        for (auto [r, c] : corners) {
            if (!(r >= 0 && r < cols && c >= 0 && c < rows)) return false;
            if (grid.at(r).at(c) != 1) return false;
        }

        return true;
    };

    int64_t count = 0;
    for (auto [r, c] : trees) {
        // int tree_cnt = 0;
        int max_size = std::min(rows - 1 - c, cols - 1 - r);
        for (int size = 1; size <= max_size; ++size) { // BUG!!! size >= 1
            if (is_square(r, c, size)) {
                // ++tree_cnt;
                ++count;
            }
        }
        // std::cout << "tree: " << "(" << r << ", " << c << ")" << " " << tree_cnt << "\n";
    }

    return count;
}

/* plan:
 * - FORTUNATELY, it seems like we can reuse our solution
 * - think of rotated square as having "swerved" sides. side of size 7 might be 3R4D
 * - the corners should also take into account "swerving" now
 * - modify original algo, but the set of corners should be modified to be generated based on size
 *   - e.g. size 1 = 4 corners
 *   - size 2 = 8 corners
 *   - size 3 = 12 corners
 * - instead of O(1), now it would be O(m) for each is_square check!
 */
inline int64_t part2(const std::string& input) {
    auto [grid, trees] = parse(input);

    int rows = grid.size();
    int cols = grid.at(0).size(); // assuming grid nonempty

    // how many squares of this size at tree r, c
    auto is_square = [grid, rows, cols](int r, int c, int size, int swerve) {
        std::vector<std::pair<int, int>> corners = {
            {r, c}, {r + swerve, c + size - swerve},
            {r + size - swerve, c - swerve}, {r + size, c + size - 2 * swerve}
        };

        for (auto [r, c] : corners) {
            if (!(r >= 0 && r < cols && c >= 0 && c < rows)) return false;
            if (grid.at(r).at(c) != 1) return false;
        }

        return true;
    };

    int64_t count = 0;
    for (auto [r, c] : trees) {
        int tree_cnt = 0;
        int max_size = std::min(rows - 1, cols - 1);
        for (int size = 1; size <= max_size; ++size) {
            for (int swerve = 0; swerve < size; ++swerve) {
                if (is_square(r, c, size, swerve)) {
                    // std::cout << "square: " << "(" << r << ", " << c << ") " << size << " " << swerve << "\n";
                    ++tree_cnt;
                    ++count;
                }
            }
        }
        std::cout << "tree: " << "(" << r << ", " << c << ")" << " " << tree_cnt << "\n";
    }
    return count;
}

}  // namespace day03
