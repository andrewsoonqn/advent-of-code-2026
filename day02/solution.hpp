#pragma once

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>

namespace day02 {

inline std::string parse(const std::string& input) {
    std::string program;
    std::istringstream in(input);
    char c;
    while (in >> c) program.push_back(c);
    return program;
}

/* plan:
 * - keep an updated map, distances
 *   - keys = {r,o,y,g,b,v}
 *   - values = distance of key from current position
 *   - e.g. roygbvroygbv, pos = 0,
 *       - then distances = {r: 6, o: 1, y: 2, g: 3, b: 4, v: 5}
 * - every turn, make the move according to the program
 *   - 1. retrieve distance of next move, e.g. move to r, move_distance = distances[r]
 *   - 2. update distances. for clr in distances, distances[clr] -= move_distance - 6
 *     - distances[i] - move_distance would be the distance from the previous clr to the new position
 *     - to get distance of next instance of clr from new position, simply + 6
 *   - considering edge cases:
 *     - what if there is no "next cycle". idt this is possible as per the question.
 */
// Total distance traveled starting at red ('r').
inline int64_t part1(const std::string& input) {
    auto program = parse(input);

    auto distances = std::unordered_map<char, int>{
        {'r', 6},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
    }; // the sequence is always roygbvroygbv..., and we always start at first r (pos 0)

    int total_distance = 0;

    for (const auto& move : program) {
        // retrieve distance to move
        int move_distance = distances.at(move);
        total_distance += move_distance;

        // update distances
        for (auto& [clr, distance] : distances) {
            distance -= move_distance;
            if (distance <= 0) {
                distance += 6;
            }
        }
    }

    return total_distance;
}

/* plan (part 2):
 * - what is the optimal arrangements of moves for maximal distance
 * - greedy approach seems to work here
 * - at the current position, just choose what would give us the largest distance gain
 * - at any position the largest distance move would to go to the same colour again
 * - once no more of the current colour, pick the colour with the highest distance instead
 * - algo:
 *   - count all the moves, into a counts hashmap, (roygbv)
 *   - keep an updated distances just as last question
 *   - while distances:
 *     - colour, first_move_distance = max distance in distances
 *
 *     - check that colour exists, if not just erase
 *
 *     // first move
 *     - total_distance += first_move_distance
 *     - update distances just as last question
 *
 *     // rest of the moves dont affect distances (-6 +6 cancels out)
 *     - total_distance += colour * (counts[colour] - 1)
 *
 *     - erase colour from distances
 * - edge cases:
 *   - the colour doesnt exist in the sequence -> extra check
 *   - only one move -> handled correctly
 */
inline int64_t part2(const std::string& input) {
    auto program = parse(input);

    auto distances = std::unordered_map<char, int>{
        {'r', 6},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
    }; // the sequence is always roygbvroygbv..., and we always start at first r (pos 0)

    int total_distance = 0;

    std::unordered_map<char, int> counts;
    for (const auto& move : program) {
        ++counts[move];
    }

    while (!distances.empty()) {
        auto best = std::max_element(
            distances.begin(), distances.end(),
            [](const auto& a, const auto& b) {
                return a.second < b.second;
        }); // O(6) == O(1)

        auto [best_colour, first_move_distance] = *best;

        auto it = counts.find(best_colour);
        if (it == counts.end()) {
            distances.erase(best_colour);
        } else {
            // make first move
            total_distance += first_move_distance;
            // std::cout << "first move for " << best_colour << ": " << first_move_distance << "\n";

            for (auto& [clr, distance] : distances) {
                distance -= first_move_distance;
                if (distance <= 0) {
                    distance += 6;
                }
            }

            // make rest of moves
            total_distance += 6 * (it->second - 1);
            // std::cout << "subsequent moves for " << best_colour << ": " << 6 * it->second << "\n";

            // clean up
            distances.erase(best_colour);
        }
    }

    return total_distance;
}

}  // namespace day02
