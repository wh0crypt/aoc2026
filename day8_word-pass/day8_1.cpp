// day8_1.cpp

#include <cerrno>
#include <cstddef>
#include <fstream>
#include <print>
#include <string>

std::string parse_value(std::ifstream &file)
{
    std::string line;
    std::getline(file, line);
    return line.substr(line.find(':') + 2);
}

void solve(std::ifstream &in_file)
{
    const std::string seed = parse_value(in_file);
    const std::size_t start = std::stoul(parse_value(in_file));
    const std::size_t length = std::stoul(parse_value(in_file));

    std::string input = seed;
    input.reserve(start + length);

    for (std::size_t i = 1; input.length() < start + length; ++i)
    {
        const std::string ext = input.substr(i - 1, i);
        input.append(ext.rbegin(), ext.rend());
    }

    const std::string password = input.substr(start - 1, length);
    std::println("The password is {}", password);
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::println(stderr, "usage: {} <in_file>", argv[0]);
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
