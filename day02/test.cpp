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
    check<int64_t>("part1 obbvb", day02::part1("obbvb"), 16);
    check<int64_t>("part1 roygbv", day02::part1("roygbv"), 11);
    check<int64_t>("part1 vbgyor", day02::part1("vbgyor"), 30);
    check<int64_t>("part1 vvvvvv", day02::part1("vvvvvv"), 35);
    // check<int64_t>("part2 obbvb", day02::part2("obbvb"), /* TODO */ 0);
    return failures == 0 ? 0 : 1;
}
