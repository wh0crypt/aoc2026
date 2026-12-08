// day7_1.cpp

#include <cerrno>
#include <cstddef>
#include <fstream>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

struct Point
{
    int x = 0;
    int y = 0;
};

Point parse_point(std::string_view str)
{
    const std::size_t sep = str.find(',');
    return {
        std::stoi(std::string(str.substr(0, sep))),
        std::stoi(std::string(str.substr(sep + 1)))
    };
}

void solve(std::ifstream &in_file)
{
    std::unordered_map<std::string, Point> points;
    std::vector<std::string> pending;

    std::string line;
    while (std::getline(in_file, line))
    {
        if (line.empty()) continue;

        std::size_t pos_at = line.find(" at ");
        if (pos_at == std::string::npos)
        {
            pending.push_back(line);
            continue;
        }

        std::string location = line.substr(0, line.find(" is "));
        points[location] = parse_point(line.substr(pos_at + 4));
    }

    std::size_t i = 0;
    while (!points.contains("SHOVEL") && !pending.empty())
    {
        const std::string &rule = pending[i];
        std::size_t pos_is = rule.find(" is ");
        std::string location = rule.substr(0, pos_is);

        if (std::size_t pos_from = rule.find(" from ");
            pos_from != std::string::npos)
        {
            std::string ref = rule.substr(pos_from + 6);
            if (!points.contains(ref))
            {
                i = (i + 1) % pending.size();
                continue;
            }

            Point delta =
                parse_point(rule.substr(pos_is + 4, pos_from - (pos_is + 4)));
            points[location] = {
                points[ref].x + delta.x,
                points[ref].y + delta.y
            };
        }
        else if (
            std::size_t pos_between = rule.find(" between ");
            pos_between != std::string::npos
        )
        {
            std::size_t pos_and = rule.find(" and ", pos_between + 9);
            std::string ref1 =
                rule.substr(pos_between + 9, pos_and - (pos_between + 9));
            std::string ref2 = rule.substr(pos_and + 5);

            if (!points.contains(ref1) || !points.contains(ref2))
            {
                i = (i + 1) % pending.size();
                continue;
            }

            points[location] = {
                (points[ref1].x + points[ref2].x) / 2,
                (points[ref1].y + points[ref2].y) / 2
            };
        }

        pending.erase(pending.begin() + static_cast<std::ptrdiff_t>(i));
        if (!pending.empty()) i %= pending.size();
    }

    std::println(
        "The SHOVEL is at {},{}",
        points["SHOVEL"].x,
        points["SHOVEL"].y
    );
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
