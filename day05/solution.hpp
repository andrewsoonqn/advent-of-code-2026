#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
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

/* plan:
 * - for i in range 0..6 (0 = identity, 1..6 = respective functions)
 * - for j in range 0..6
 * - for k in range 0..6
 * - apply to 0, i then j then k
 * - add to a set
 * - count number of elements in set
 * - O(F^3) time
 */
// Sum of all distinct numbers reachable in at most 3 button presses.
inline int64_t part1(const std::string& input) {
    auto op_strings = parse(input);

    struct Operation {
        std::string name;
        std::function<int(int)> call;
    };

    const auto get_op = [](const std::string& op) -> std::function<int(int)>{
        if (op == "oct") {
            return [](int num) {
                int sum = 0;
                int pos = 0;
                while (num != 0) {
                    sum += (num % 8) * std::pow(10, pos);
                    num /= 8;
                    ++pos;
                }
                return sum;
            };
        }
    
        if (op == "bksp") {
            return [](int num) { return num / 10; };
        }
    
        if (op.size() == 4 && op.substr(1, 2) == "->") {
            return [from = op.front(), to = op.back()](int num) {
                auto digits = std::to_string(num);
                for (char& digit : digits) {
                    if (digit == from) digit = to;
                }
                return std::stoi(digits);
            };
        }
    
        if (!op.empty() && op.front() == '*') {
            return [factor = std::stoi(op.substr(1))](int num) {
                return num * factor;
            };
        }
    
        if (!op.empty() && op.front() == '/') {
            return [divisor = std::stoi(op.substr(1))](int num) {
                return num / divisor;
            };
        }
    
        return [digits = op](int num) {
            return std::stoi(std::to_string(num) + digits);
        };
    };

    std::vector<Operation> ops;
    for (const auto& op_string : op_strings) {
        ops.push_back({"[" + op_string + "]" , get_op(op_string)});
    }

    int ops_count = ops.size();
    
    std::map<int, std::string> results;
    for (int i = 0; i < ops_count; ++i) {
        for (int j = 0; j < ops_count; ++j) {
            for (int k = 0; k < ops_count; ++k) {
                int result = ops[k].call(ops[j].call(ops[i].call(0)));
                results.insert({result, ops[i].name + ops[j].name + ops[k].name});
            }
        }
    }

    std::cout << "\n";
    int total = 0;
    for (const auto& [result, op] : results) {
        std::cout << result << ": " << op << "\n";
        total += result;
    }
    return total;
}

inline int64_t part2(const std::string& input) {
    auto op_strings = parse(input);

    struct Operation {
        std::string name;
        std::function<int(int)> call;
    };

    const auto get_op = [](const std::string& op) -> std::function<int(int)>{
        if (op == "oct") {
            return [](int num) {
                int sum = 0;
                int pos = 0;
                while (num != 0) {
                    sum += (num % 8) * std::pow(10, pos);
                    num /= 8;
                    ++pos;
                }
                return sum;
            };
        }
    
        if (op == "bksp") {
            return [](int num) { return num / 10; };
        }
    
        if (op.size() == 4 && op.substr(1, 2) == "->") {
            return [from = op.front(), to = op.back()](int num) {
                auto digits = std::to_string(num);
                for (char& digit : digits) {
                    if (digit == from) digit = to;
                }
                return std::stoi(digits);
            };
        }
    
        if (!op.empty() && op.front() == '*') {
            return [factor = std::stoi(op.substr(1))](int num) {
                return num * factor;
            };
        }
    
        if (!op.empty() && op.front() == '/') {
            return [divisor = std::stoi(op.substr(1))](int num) {
                return num / divisor;
            };
        }
    
        return [digits = op](int num) {
            return std::stoi(std::to_string(num) + digits);
        };
    };

    std::vector<Operation> ops;
    for (const auto& op_string : op_strings) {
        ops.push_back({"[" + op_string + "]" , get_op(op_string)});
    }

    /*
     * bfs
     * - stop condition being the set is same for 2 turns. 
     * 
     */

    std::set<int> results = {0};
    std::set<int> prev_results = {0};
    while (true) {
        prev_results = results;
        for (const auto& result : results) {
            for (const auto& op : ops) {
                int val = op.call(result);
                if (val >= 10000) {
                    continue;
                }

                results.insert(val);
            }
        }
        if (results == prev_results) break;
    }

    std::cout << "\n";
    int total = 0;
    for (int result : results) {
        std::cout << result << "\n";
        total += result;
    }
    return total;
}

}  // namespace day05
