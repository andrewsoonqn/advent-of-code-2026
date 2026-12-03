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
    check<int64_t>("part1 one-1", day03::part1(
        "#...#\n.....\n.....\n.....\n#...#\n"), 1);
    check<int64_t>("part1 one-2", day03::part1(
        ".#..#\n.....\n.....\n.#..#\n.....\n"), 1);
    check<int64_t>("part1 one-3", day03::part1(
        ".....\n.....\n.##..\n.##..\n.....\n"), 1);
    check<int64_t>("part1 one-4", day03::part1(
        "#.###\n.##.#\n##.##\n.#.#.\n.##.#\n"), 1);

    check<int64_t>("part1 two-1", day03::part1(
        "#..#\n.##.\n.##.\n#..#\n"), 2);
    check<int64_t>("part1 two-2", day03::part1(
        "#...#\n.....\n..#.#\n.....\n#.#.#\n"), 2);
    check<int64_t>("part1 two-3", day03::part1(
        "#...#..\n.......\n..#...#\n.......\n#...#..\n.......\n..#...#\n"), 2);
    check<int64_t>("part1 two-4", day03::part1(
        ".##..\n.##.#\n.....\n#.##.\n..##.\n"), 2);

    check<int64_t>("part1 five", day03::part1(
        "#.#.#\n.....\n#.#.#\n.....\n#.#.#\n"), 5);
    check<int64_t>("part1 thirty", day03::part1(
        "#####\n#####\n#####\n#####\n#####\n"), 30);

    // check<int64_t>("part2", day03::part2(...), /* TODO */ 0);
    return failures == 0 ? 0 : 1;
}
