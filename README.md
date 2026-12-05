# aoc2026

Advent of Code 2026 solutions.

## Requirements

- **CMake** 3.20 or higher
- A **C++23** compliant compiler:
  - GCC 14+ (required for `<print>`)
  - Clang 18+ (with `libc++` or `libstdc++` 14+)
  - MSVC 19.37+ (Visual Studio 2022 17.7+)

## Compilation

Configure the build directory once:

```bash
cmake -B build .
```

Build all exercises:

```bash
cmake --build build
```

Build a specific exercises:

```bash
cmake --build build --target day1_2
```

Run an exercise:

```bash
./build/day1_2 input.txt # On Linux/MacOS
.\build\Debug\day1_2.exe input.txt # On Windows
```
