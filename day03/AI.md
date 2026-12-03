# Day 3 AI note

AI wrote this note and I checked it.

- AI set up the boilerplate (`main.cpp`, `test.cpp`, `example.txt`, `parse` helper) and copied the Part 1 puzzle text into `problem.md`.
- I came up with both approaches: iterating over trees and side lengths to check the 4 corners for Part 1, and generalizing to rotated ("swerved") squares with a `swerve` offset for Part 2.
- I asked AI whether an `O(T * m)` / `o(T * m)` bound was possible (only the answer yes/no and nothing else).
- Zed inline edit predictions were off (`provider: "none"`). I used Zed's Ask chat for C++ syntax and concepts (`push_back` vs `emplace_back`, `std::vector` initialization, range-based `for` with `char`, using a lambda since C++ disallows nested named functions, and structured bindings over `std::pair`).
- On Part 1, Zed chat also pointed out why my loop was not running (`trees` was still empty).
