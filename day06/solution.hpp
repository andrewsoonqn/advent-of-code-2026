#pragma once

#include <algorithm>
#include <cstdint>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace day06 {

// Parses "u-v1,v2,..." lines into an undirected adjacency list.
inline std::unordered_map<int, std::vector<int>> parse(const std::string& input) {
    std::unordered_map<int, std::vector<int>> adj;
    std::istringstream in(input);
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        auto dash = line.find('-');
        if (dash == std::string::npos) continue;

        int u = std::stoi(line.substr(0, dash));
        std::istringstream rhs(line.substr(dash + 1));
        std::string tok;
        while (std::getline(rhs, tok, ',')) {
            if (tok.empty()) continue;
            int v = std::stoi(tok);
            auto& nu = adj[u];
            if (std::find(nu.begin(), nu.end(), v) == nu.end()) nu.push_back(v);
            auto& nv = adj[v];
            if (std::find(nv.begin(), nv.end(), u) == nv.end()) nv.push_back(u);
        }
    }
    return adj;
}

// ID of the light exactly in the middle of the square grid.
inline int64_t part1(const std::string& input) {
    auto adj = parse(input);
    (void)adj;
    // TODO
    return 0;
}

inline int64_t part2(const std::string& input) {
    auto adj = parse(input);
    (void)adj;
    // TODO: unlocks after part 1
    return 0;
}

}  // namespace day06
