// day2_2.cpp

#include <algorithm>
#include <cerrno>
#include <cstddef>
#include <fstream>
#include <print>
#include <string>
#include <string_view>

void solve(std::ifstream &in_file)
{
    std::string line;
    std::getline(in_file, line);

    constexpr std::string_view waypoints = "roygbv";
    constexpr std::size_t n = waypoints.size();

    std::string arranged_line;
    arranged_line.reserve(line.size());

    // exhaust 'r' first, then traverse the ring backwards
    for (char c : std::string_view("rvbgyo"))
    {
        arranged_line.append(std::ranges::count(line, c), c);
    }

    std::size_t distance = 0;
    std::size_t pos = 0;

    for (char c : arranged_line)
    {
        const std::size_t target = waypoints.find(c);

        // modular forward distance mapped to [1, n]
        distance += (target + n - pos - 1) % n + 1;
        pos = target;
    }

    std::println("Total traveled distance: {}", distance);
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::println(stderr, "usage: {} <input_file>", argv[0]);
        return 1;
    }

    std::ifstream in_file(argv[1]);
    if (!in_file.is_open())
    {
        std::println(stderr, "error: couldn't open input file: {}", errno);
        return 1;
    }

    solve(in_file);
    in_file.close();
    return 0;
}
