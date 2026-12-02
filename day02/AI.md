# Day 2 AI note

AI wrote this note and I checked it.

- AI set up the boilerplate (`main.cpp`, `test.cpp`, `example.txt`, `parse` helper) and copied the Part 1 puzzle text into `problem.md`.
- I came up with both approaches: maintaining a `distances` map for Part 1, and a greedy farthest-remaining-color strategy for Part 2.
- Zed inline edit predictions were off (`provider: "none"`). I used Zed's Ask chat for C++ syntax and concepts (`std::unordered_map` init/lookup/iteration/printing, `const auto&` vs `auto`, `std::map` vs `std::unordered_map`, dereferencing `std::max_element` for structured bindings, and C++ negative modulo behavior).
- On Part 1, Zed chat also helped debug a `char` vs `std::string` map key mismatch and three logic bugs (uninitialized `total_distance`, starting `'r'` at `6` instead of `0`, and adding `6` only when `distance <= 0`). I honestly regret this and should have spent more time trying and asking questions instead of asking what was wrong. Part 2 was all by myself.
