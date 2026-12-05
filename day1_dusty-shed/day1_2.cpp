// day1_2.cpp

#include <algorithm>
#include <array>
#include <cerrno>
#include <cstdint>
#include <fstream>
#include <print>
#include <set>

void solve(std::ifstream &in_file)
{
    std::multiset<std::uint16_t> nums;
    for (std::uint16_t num; in_file >> num;)
    {
        nums.emplace(num);
    }

    std::array<std::uint16_t, 3> top{};
    for (auto &slot : top)
    {
        slot = *std::ranges::min_element(
            nums,
            {},
            [&nums](std::uint16_t n) { return nums.count(n); }
        );

        // erasing by value removes all occurrences
        nums.erase(slot);
    }

    // cast to 64-bit to prevent integer overflow
    std::println(
        "Multiplication of the three least repeated ids: {}",
        static_cast<std::uint64_t>(top[0]) * top[1] * top[2]
    );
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
