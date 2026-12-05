// day3_2.cpp

#include <algorithm>
#include <array>
#include <cerrno>
#include <fstream>
#include <optional>
#include <print>
#include <set>
#include <string>
#include <utility>
#include <vector>

using Point = std::pair<int, int>;

struct Square
{
    std::array<Point, 4> points;

    // canonicalize vertex order to avoid duplicates across rotations
    Square(Point p0, Point p1, Point p2, Point p3) : points{p0, p1, p2, p3}
    {
        std::ranges::sort(points);
    }

    auto operator<=>(const Square &) const = default;
};

[[nodiscard]] std::optional<Square> find_square(
    int i,
    int j,
    const std::vector<std::string> &map_rows,
    const std::set<Square> &seen_squares
)
{
    const auto is_hash = [&](int r, int c)
    {
        return r >= 0 && r < static_cast<int>(map_rows.size()) && c >= 0 &&
               c < static_cast<int>(map_rows[r].size()) &&
               map_rows[r][c] == '#';
    };

    for (int k = 0; k < static_cast<int>(map_rows.size()); ++k)
    {
        for (int l = 0; l < static_cast<int>(map_rows[k].length()); ++l)
        {
            if ((k == i && l == j) || map_rows[k][l] != '#') continue;

            // rotate vector (dr, dc) 90 degrees to find the other two
            // perpendicular corners
            int dr = k - i;
            int dc = l - j;

            int r1 = i + dc;
            int c1 = j - dr;
            int r2 = k + dc;
            int c2 = l - dr;

            if (is_hash(r1, c1) && is_hash(r2, c2))
            {
                const Square sq = {{i, j}, {r1, c1}, {k, l}, {r2, c2}};
                if (!seen_squares.contains(sq)) return sq;
            }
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
    for (int i = 0; i < static_cast<int>(map_rows.size()); ++i)
    {
        for (int j = 0; j < static_cast<int>(map_rows[i].length()); ++j)
        {
            if (map_rows[i][j] != '#') continue;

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
