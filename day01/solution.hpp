#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace day01 {

inline std::vector<int64_t> parse(const std::string& input) {
    std::vector<int64_t> ids;
    std::istringstream in(input);
    int64_t id;
    while (in >> id) ids.push_back(id);
    return ids;
}

/* plan:
 * - split the string by /n -> get a list of IDs
 * - scan through list of IDs, there will be at most 6 ids
 * - append IDs into a data structure*, keeping track of (ID, fq)
 * - get MAX 3 IDs
 *
 * *should we use a hashmap? a heap?
 * - operations
 *   - push/update: hashmap O(1), heap O(logn)
 *   - build heap: O(n)
 *   - retrieve max: hashmap O(n), heap O(logn)
 * - therefore, using both hashmap or heap leads to O(n) time
 * - however, i'm betting on part2 using a heap
 */

// Product of the three most common IDs.
inline int64_t part1(const std::string& input) {
    auto ids = parse(input);

    auto fqs = std::unordered_map<int64_t, int>();
    for (auto id : ids) ++fqs[id];

    int64_t product = 1;

    if (fqs.size() < 3) {
        throw std::invalid_argument("need at least three distinct IDs");
    }

    // how do we handle cases where we do not have >=3 distinct ids?
    for (int i = 0; i < 3; ++i) { // assumes at least 3 distinct ids
        auto best = std::max_element(fqs.begin(), fqs.end(),
            [](const auto& a, const auto& b) {
                return a.second < b.second;
            });

        product *= best->first;
        fqs.erase(best);
    }

    return product;
}

inline int64_t part2(const std::string& input) {
    auto ids = parse(input);

    auto fqs = std::unordered_map<int64_t, int>();
    for (auto id : ids) ++fqs[id];

    int64_t product = 1;

    if (fqs.size() < 3) {
        throw std::invalid_argument("need at least three distinct IDs");
    }

    // how do we handle cases where we do not have >=3 distinct ids?
    for (int i = 0; i < 3; ++i) { // assumes at least 3 distinct ids
        auto best = std::max_element(fqs.begin(), fqs.end(),
            [](const auto& a, const auto& b) {
                return a.second > b.second;
            });

        product *= best->first;
        fqs.erase(best);
    }

    return product;
}

}  // namespace day01
