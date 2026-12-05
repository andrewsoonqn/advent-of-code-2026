# Day 5 AI note

AI wrote this note and I checked it.

- AI set up the boilerplate (`main.cpp`, `test.cpp`, `example.txt`, `parse` helper) and copied the Part 1 puzzle text into `problem.md`.
- I came up with both approaches: evaluating combinations of up to 3 button presses for Part 1, and expanding reachable numbers under 10000 until convergence (BFS) for Part 2.
- Zed inline edit predictions were off (`provider: "none"`). I used Zed's Ask chat for C++ syntax and concepts (integer division, `std::to_string`/`std::stoi`, `std::function<int(int)>`, `std::map`, `std::pow`, set copy/equality), debugging a `Bus error: 10` and a `char` concatenation error, and writing the `get_op` dispatcher from my existing button functions.
