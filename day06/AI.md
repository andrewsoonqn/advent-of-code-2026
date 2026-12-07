# Day 6 AI note

AI wrote this note and I checked it.

- AI set up the boilerplate (`main.cpp`, `test.cpp`, `example.txt`, `parse` helper) and copied the Part 1 puzzle text into `problem.md`.
- For Part 1, I came up with the 4-corner simultaneous BFS approach myself.
- Zed inline edit predictions were off (`provider: "none"`). I used Zed's Ask chat for C++ syntax and debugging (iterators, `visited.find`, `Trace/BPT trap: 5` / referencing issue, structured bindings on `std::list<std::pair<int, int>>`) and for talking through Part 2 when I got stuck.
- For Part 2, after my Manhattan trilateration approach produced 19 candidates, AI explained the Manhattan diamond overlap, suggested the 2-adjacent-corner BFS + 8-orientation alignment approach, and caught the rotate-before-shift order in my plan.
