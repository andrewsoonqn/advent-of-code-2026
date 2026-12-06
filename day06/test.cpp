#include <iostream>
#include <string>

#include "solution.hpp"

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
    const std::string example =
        "7-8\n"
        "6-9,8\n"
        "1-4,6\n"
        "5-7,6,2\n"
        "9-2,4\n"
        "3-1\n"
        "8-3\n";
    check<int64_t>("part1 example", day06::part1(example), 6);
    // check<int64_t>("part2 example", day06::part2(example), /* TODO */ 0);
    return failures == 0 ? 0 : 1;
}
