#pragma once

#include <array>
#include <cstdint>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace day04 {

inline std::vector<std::string> parse(const std::string& input) {
    std::vector<std::string> barcodes;
    std::istringstream in(input);
    std::string line;
    while (in >> line) barcodes.push_back(line);
    return barcodes;
}

/* plan:
 * - iterate through barcodes, keep track of a running total of the counts of each barcode
 * - for each barcode:
 *   - construct hashmap, positions, for each colour, keep a list of positions, positions lists are naturally sorted but dont have to
 *   - in the case of all ? count is 1. i.e. no colours in hashmap
 *   - for i in range of length of barcode:
 *     - for each colour,
 *       - pos % i, for each position in list must be equal, then colour valid
 *       - all colours must be valid then i is valid
 *     - if i is viable then return!
 *
 * - can we do binary search??
 *   - no, i dont think answer is FFFFTTTT. easily we can find a counterexample
 */
// Total minimum instructions required to reprint all barcodes.
inline int64_t part1(const std::string& input) {
    auto barcodes = parse(input);
    
    int64_t total = 0;
    for (auto barcode : barcodes) {
        // print
        std::cout << "\n" << barcode << "\n";
        std::unordered_map<char, std::vector<int>> positions;

        // build positions
        int position = 0;
        for (char colour : barcode) {
            if (colour == '?') {
                ++position;
                continue;
            } else {
                positions[colour].push_back(position);
            }

            ++position;
        }
        
        // for (const auto& [colour, ps] : positions) {
        //     // print
        //     std::cout << colour;
        //     for (const auto p : ps) {
        //         std::cout << " " << p;
        //     }
        //     std::cout << "\n";
        // }

        bool valid;
        for (int i = 1; i <= barcode.length(); ++i) {
            // print
            std::cout << "i: " << i << "\n";
            valid = true;

            std::unordered_map<int, char> colour_at_idx;

            for (const auto& [colour, ps] : positions) {
                for (const auto p : ps) {
                    auto prev_colour = colour_at_idx.find(p % i);
                    if (prev_colour != colour_at_idx.end()
                        && prev_colour->second != colour) {
                        valid = false;
                        break;
                    } else {
                        colour_at_idx[p % i] = colour;
                    }
                }

                if (!valid) {
                    break;
                }
            }

            if (valid) {
                std::cout << "count " << i << "\n";
                total += i;
                break;
            }
        }
    }
    
    return total;
}

inline std::string parse_part2(const std::string& input) {
    std::string barcode;
    std::istringstream in(input);
    std::string line;
    while (in >> line) barcode += line;
    return barcode;
}

inline int64_t part2(const std::string& input) {
    auto barcode = parse_part2(input);
    
    // print
    std::cout << "\n" << barcode << "\n";
    std::unordered_map<char, std::vector<int>> positions;

    // build positions
    int position = 0;
    for (char colour : barcode) {
        if (colour == '?') {
            ++position;
            continue;
        } else {
            positions[colour].push_back(position);
        }

        ++position;
    }
    
    for (const auto& [colour, ps] : positions) {
        // print
        std::cout << colour;
        for (const auto p : ps) {
            std::cout << " " << p;
        }
        std::cout << "\n";
    }

    bool valid;
    for (int i = 1; i <= barcode.length(); ++i) {
        // print
        std::cout << "i: " << i << "\n";
        valid = true;

        std::unordered_map<int, char> colour_at_idx;

        for (const auto& [colour, ps] : positions) {
            for (const auto p : ps) {
                auto prev_colour = colour_at_idx.find(p % i);
                if (prev_colour != colour_at_idx.end()
                    && prev_colour->second != colour) {
                    valid = false;
                    break;
                } else {
                    colour_at_idx[p % i] = colour;
                }
            }

            if (!valid) {
                break;
            }
        }

        if (valid) {
            return i;
        }
    }
}

}  // namespace day04
