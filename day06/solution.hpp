#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <list>
#include <ostream>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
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

/* plan:
 * - find the corners in the adj list
 *   - because the solution is GUARANTEED to be a square, we can easily find members whose lists are exactly size 2
 *   - this process takes O(1) per node and O(n) total. n = number of nodes
 * - do bfs from nodes
 *   - it would be good if we knew which ones were opposite corners, but we dont so we need to do all 4
 *   - we would stop the bfs when all 4 frontiers have the same node
 *   - maintain 4 fifo queues for each corner
 *   - while each queue (pick one as all queues should have the same amount of nodes) is not empty:
 *   - for each queue
 *     - add all elements in the queue into a map, {node number: count}. assuming that numbers are unique
 *     - when adding, check count, if == 4 then we can return this number as our answer.
 *       - we are guaranteed to reach this. so, we dont need to consider edge cases, e.g. queue empty, but no such node
 *     - update queue with frontier.
 *   - clear map
 *   - invariant is that after each iteration:
 *     - each 4 queue is up to date with its frontier
 *     - each map is correctly updated and checked thoroughly
 *     - the updating of queues does not affect the map, as all the previous frontiers have been added to the map already
 *   - we iterate through O(2n) nodes each 2 times, one for map O(1), one for bfs O(1) = O(n) time
 */
// ID of the light exactly in the middle of the square grid.
inline int64_t part1(const std::string& input) {
    auto adj = parse(input);
    // for (const auto& [x, ns] : adj) {
    //     std::cout << "\n" << x << ": ";
    //     for (const auto& n : ns) {
    //         std::cout << n << ", ";
    //     }
    // }
    std::cout << "\n";

    std::cout << "total: " << adj.size() << ", side: " << pow(adj.size(), 0.5) << "\n";

    std::vector<int> corners;
    for (const auto& [x, ns] : adj) {
        if (ns.size() == 2) {
            corners.push_back(x);
        }
    }
    // print corners
    std::cout << "corners: ";
    for (const auto& x : corners) std::cout << x << " ";
    std::cout << "\n";

    std::vector<std::list<int>> queues = {
        {corners[0]}, {corners[1]}, {corners[2]}, {corners[3]}
    };

    std::vector<std::set<int>> visited_sets {
        {corners[0]}, {corners[1]}, {corners[2]}, {corners[3]}
    };

    while (!queues[0].empty()) {
        std::unordered_map<int, int> counts;
        for (int i = 0; i < 4; ++i) {
            auto& q = queues[i];
            auto& visited = visited_sets[i];
            
            // add nodes to map, check for middle (count == 4)
            int size = 0;
            for (auto it = q.begin(); it != q.end(); ++it) {
                ++counts[*it];
                // std::cout << "inc " << *it << " " << counts[*it] << "\n";
                if (counts[*it] == 4) {
                    std::cout << "ans: " << "\n";
                    std::cout << *it << " " << counts[*it] << "\n";
                    return *it;
                }
                ++size;
            }
            // print resulting counts
            // std::cout << "counts" << "\n";
            // for (const auto& [x, count] : counts) {
            //     std::cout << x << ": " << count << "\n";
            // }

            // update queue with new frontier
            std::cout << "update queue ";
            for (int i = 0; i < size; ++i) {
                int x = *q.begin();
                q.pop_front();
                // std::cout << x << ", nbs: ";
                for (const auto nb : adj[x]) {
                    if (visited.find(nb) == visited.end()) {
                        q.push_back(nb);
                        visited.insert(nb);
                        std::cout << nb << " ";
                    }
                }
            }
            std::cout << "\n";
            std::cout << "\n" << "---" << "\n";
        }

        counts = std::unordered_map<int, int>();
    }

    
    
    return 0;
}

/* plan:
 * - bfs from each corner
 * - get the r, c of 1, 2, 3, 2026
 * - for orientations (+-r, +-c) (-+c, -+r)
 *   - for each 1, 2, 3, 2026
 *     - r_rot, c_rot = orientation ON TOP OF SHIFTED
 *     - transpose 1 to be 47, 30
 *     - i.e. we need to shift by 47 - x1, 30 - y1
 *     - r_shift, c_shift
 *     - check that 1, 2, 3 r_shift, cshift = the ideal r_true c_true
 *     - then we can get 2026 r_ans c_ans (true of target)
 */
// returns the distance of all points from the specified start
inline std::unordered_map<int, int> bfs_dist(
    const std::unordered_map<int, std::vector<int>>& adj,
    int start
) {
    std::unordered_map<int, int> dist;
    std::queue<int> q;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int curr = q.front();
        q.pop();

        for (int nb : adj.at(curr)) {
            if (dist.find(nb) != dist.end()) continue;
            dist[nb] = dist[curr] + 1;
            q.push(nb);
        }
    }

    return dist;
}

inline int64_t part2(const std::string& input) {
    std::cout << "\n";
    auto adj = parse(input);

    std::vector<int> corners;
    for (const auto& [x, ns] : adj) {
        if (ns.size() == 2) {
            corners.push_back(x);
        }
    }
    
    // print corners
    std::cout << "corners: ";
    for (const auto& x : corners) std::cout << x << " ";
    std::cout << "\n";

    int side = pow(adj.size(), 0.5);
    
    int C0 = corners.at(0);
    auto from_C0 = bfs_dist(adj, C0);
    int C1 = -1;
    for (const auto& corner : corners) {
        if (from_C0.at(corner) == side - 1) {C1 = corner; break;}
    }
    auto from_C1 = bfs_dist(adj, C1);
    
    auto get_local = [&](int id) -> std::pair<int, int> {
        int d0 = from_C0.at(id);
        int d1 = from_C1.at(id);
        return {(d0 + d1 - (side - 1)) / 2, (d0 - d1 + (side - 1)) / 2};
    };
    
    auto local1 = get_local(1);
    auto local2 = get_local(2);
    auto local3 = get_local(3);
    auto local2026 = get_local(2026);
    
    for (int swap_rc : {0, 1}) {
        for (int sr : {1, -1}) {
            for (int sc : {1, -1}) {
                auto orient = [&](std::pair<int, int> p) -> std::pair<int, int> {
                    auto [r, c] = p;
                    if (swap_rc) std::swap(r, c);
                    return {sr * r, sc * c};
                };
    
                auto [r1_rot, c1_rot] = orient(local1);
                int r_shift = 47 - r1_rot;
                int c_shift = 30 - c1_rot;
    
                auto [r2_rot, c2_rot] = orient(local2);
                auto [r3_rot, c3_rot] = orient(local3);
                if (r2_rot + r_shift == 29 && c2_rot + c_shift == 59 &&
                    r3_rot + r_shift == 56 && c3_rot + c_shift == 35) {
                    auto [rt_rot, ct_rot] = orient(local2026);
                    int r_ans = rt_rot + r_shift;
                    int c_ans = ct_rot + c_shift;
                    std::cout << r_ans << "," << c_ans << "\n";
                }
            }
        }
    }
    return 0;
}

}  // namespace day06
