// day3_1.cpp

#include <array>
#include <cerrno>
#include <fstream>
#include <optional>
#include <print>
#include <set>
#include <string>
#include <utility>
#include <vector>

using Point = std::pair<std::size_t, std::size_t>;

struct Square
{
    std::array<Point, 4> points;

    auto operator<=>(const Square &) const = default;
};

[[nodiscard]] std::optional<Square> find_square(
    std::size_t i,
    std::size_t j,
    const std::vector<std::string> &map_rows,
    const std::set<Square> &seen_squares
)
{
    // scan downwards along column 'j' for the bottom-left corner
    for (std::size_t k = i + 1; k < map_rows.size(); ++k)
    {
        if (map_rows[k][j] != '#') continue;

        const std::size_t side = k - i;

        // check bounds and verify top-right and bottom-right corners
        if (j + side < map_rows[k].length() && map_rows[i][j + side] == '#' &&
            map_rows[k][j + side] == '#')
        {
            const Square sq = {
                {{{i, j}, {i, j + side}, {k, j}, {k, j + side}}}
            };
            if (!seen_squares.contains(sq)) return sq;
        }
    }

    return std::nullopt;
}

void solve(std::ifstream &in_file)
{
    std::vector<std::string> map_rows;
    for (std::string line; std::getline(in_file, line);)
    {
        map_rows.push_back(std::move(line));
    }

    std::set<Square> seen_squares;
    for (std::size_t i = 0; i < map_rows.size(); ++i)
    {
        for (std::size_t j = 0; j < map_rows[i].length(); ++j)
        {
            if (map_rows[i][j] == '#') continue;

            while (auto sq = find_square(i, j, map_rows, seen_squares))
            {
                seen_squares.insert(*sq);
            }
        }
    }

    std::println("The map contains {} squares.", seen_squares.size());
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
