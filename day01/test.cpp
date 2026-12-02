#include <iostream>
#include <string>

#include "solution.hpp"

static const std::string EXAMPLE =
    "57\n57\n55\n57\n76\n78\n57\n45\n43\n78\n43\n"
    "76\n43\n78\n57\n45\n57\n76\n43\n43\n76\n";

static int failures = 0;

template <typename T>
static void check(const char* name, T got, T want) {
    if (got == want) {
        std::cout << "PASS " << name << '\n';
    } else {
        std::cout << "FAIL " << name << ": got " << got << ", want " << want << '\n';
        ++failures;
    }
}

int main() {
    check<int64_t>("part1 example", day01::part1(EXAMPLE), 186276);
    // check<int64_t>("part2 example", day01::part2(EXAMPLE), /* TODO */ 0);
    return failures == 0 ? 0 : 1;
}
