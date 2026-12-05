#include <fstream>
#include <iostream>
#include <sstream>

#include "solution.hpp"

int main(int argc, char** argv) {
    const char* path = argc > 1 ? argv[1] : "day05/input.txt";
    std::ifstream file(path);
    if (!file) {
        std::cerr << "cannot open " << path << '\n';
        return 1;
    }
    std::stringstream buf;
    buf << file.rdbuf();
    const std::string input = buf.str();

    std::cout << "Part 1: " << day05::part1(input) << '\n';
    std::cout << "Part 2: " << day05::part2(input) << '\n';
}
