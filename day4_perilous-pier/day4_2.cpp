// day4_2.cpp

#include <cerrno>
#include <fstream>
#include <print>
#include <string>
#include <string_view>

// check if 'line' can be formed by repeating a pattern of length 'period'
[[nodiscard]] bool has_period(std::string_view line, std::size_t period)
{
    std::string pattern(period, '?');

    for (std::size_t i = 0; i < line.length(); ++i)
    {
        if (line[i] == '?') continue;

        char &slot = pattern[i % period];
        if (slot == '?')
        {
            slot = line[i];
        }
        else if (slot != line[i])
        {
            return false;
        }
    }

    return true;
}

void solve(std::ifstream &in_file)
{
    std::string barcode;
    for (std::string line; std::getline(in_file, line);)
    {
        barcode += line;
    }

    std::size_t min_period = 0;
    for (std::size_t period = 1; period <= barcode.length(); ++period)
    {
        if (has_period(barcode, period))
        {
            min_period = period;
            break;
        }
    }

    std::println("Total number of instructions: {}", min_period);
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
