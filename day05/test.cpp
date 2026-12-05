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
    const std::string example = "[9] [*9] [/2] [1->9] [oct] [bksp]\n";
    check<int64_t>("part1 example", day05::part1(example), 4268);
    // check<int64_t>("part2 example", day05::part2(example), /* TODO */ 0);
    return failures == 0 ? 0 : 1;
}
