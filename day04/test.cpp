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
    check<int64_t>("part1 rgbrgbrgbr", day04::part1("rgbrgbrgbr"), 3);
    check<int64_t>("part1 ?rv", day04::part1("?rv"), 2);
    check<int64_t>("part1 o??v???y", day04::part1("o??v???y"), 5);
    check<int64_t>("part1 ??bg?v??", day04::part1("??bg?v??"), 4);
    check<int64_t>("part1 ??b?????", day04::part1("??b?????"), 1);
    check<int64_t>("part1 ???", day04::part1("???"), 1);

    const std::string example =
        "rgbrgbrgbr\n"
        "?rv\n"
        "o??v???y\n"
        "??bg?v??\n"
        "??b?????\n"
        "???\n";
    check<int64_t>("part1 full example", day04::part1(example), 16);

    // check<int64_t>("part2 full example", day04::part2(example), /* TODO */ 0);
    return failures == 0 ? 0 : 1;
}
