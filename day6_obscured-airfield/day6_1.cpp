// day6_1.cpp

#include <algorithm>
#include <cerrno>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <print>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

[[nodiscard]] int parse_int(std::string_view sv)
{
    int value = 0;
    std::from_chars(sv.data(), sv.data() + sv.size(), value);
    return value;
}

void solve(std::ifstream &in_file)
{
    std::unordered_map<std::uint16_t, std::unordered_set<std::uint16_t>> lights;

    for (std::string line; std::getline(in_file, line);)
    {
        if (line.empty()) continue;

        const std::string_view sv = line;
        const std::size_t sep = sv.find('-');
        const std::uint16_t id = parse_int(sv.substr(0, sep));

        std::string_view rest = sv.substr(sep + 1);
        while (!rest.empty())
        {
            const std::size_t comma = rest.find(',');
            const int neighbor = parse_int(rest.substr(0, comma));

            lights[id].insert(neighbor);
            lights[neighbor].insert(id);

            if (comma == std::string_view::npos) break;
            rest.remove_prefix(comma + 1);
        }
    }

    // nodes with degree 2 are the 4 corners of the grid
    std::vector<std::uint16_t> corners;
    for (const auto &[id, neighbors] : lights)
    {
        if (neighbors.size() == 2)
        {
            corners.push_back(id);
        }
    }

    std::unordered_map<std::uint16_t, std::vector<std::uint16_t>> dists;
    for (std::uint16_t corner : corners)
    {
        std::unordered_set<std::uint16_t> current = {corner};
        std::unordered_set<std::uint16_t> visited = {corner};

        for (std::uint16_t dist = 0; !current.empty(); ++dist)
        {
            std::unordered_set<std::uint16_t> next_level;
            for (std::uint16_t node : current)
            {
                dists[node].push_back(dist);
                for (std::uint16_t neighbor : lights[node])
                {
                    if (visited.insert(neighbor).second)
                    {
                        next_level.insert(neighbor);
                    }
                }
            }

            current = std::move(next_level);
        }
    }

    // center node of an N x N grid sits at Manhattan distance N - 1 from all 4
    // corners
    const auto n = static_cast<std::uint16_t>(std::sqrt(lights.size()));
    const std::uint16_t target_dist = n - 1;

    for (const auto &[id, corner_dists] : dists)
    {
        if (std::ranges::all_of(
                corner_dists,
                [target_dist](int d) { return d == target_dist; }
            ))
        {
            std::println(
                "ID of the light exactly in the middle of the grid: {}",
                id
            );
            break;
        }
    }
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
