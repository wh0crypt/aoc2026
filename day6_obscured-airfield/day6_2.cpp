// day6_2.cpp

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

using Point = std::pair<int, int>;

[[nodiscard]] int parse_int(std::string_view sv)
{
    int value = 0;
    std::from_chars(sv.data(), sv.data() + sv.size(), value);
    return value;
}

void solve(std::ifstream &in_file)
{
    std::unordered_map<int, std::unordered_set<int>> lights;

    for (std::string line; std::getline(in_file, line);)
    {
        if (line.empty()) continue;

        const std::string_view sv = line;
        const std::size_t sep = sv.find('-');
        const int id = parse_int(sv.substr(0, sep));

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
    std::vector<int> corners;
    for (const auto &[id, neighbors] : lights)
    {
        if (neighbors.size() == 2)
        {
            corners.push_back(id);
        }
    }

    const int n = static_cast<int>(std::sqrt(lights.size()));
    std::vector<std::vector<int>> grid(n, std::vector<int>(n, -1));
    std::unordered_set<int> used;

    // reconstruct top border starting from an arbitrary corner (border nodes
    // have degree <= 3)
    grid[0][0] = corners[0];
    used.insert(corners[0]);

    for (int col = 1; col < n; ++col)
    {
        const int prev = grid[0][col - 1];
        for (int neighbor : lights[prev])
        {
            if (lights[neighbor].size() <= 3 && used.insert(neighbor).second)
            {
                grid[0][col] = neighbor;
                break;
            }
        }
    }

    // fill remaining rows downwards using the unique unvisited neighbor of the
    // cell above
    for (int row = 1; row < n; ++row)
    {
        for (int col = 0; col < n; ++col)
        {
            const int above = grid[row - 1][col];
            for (int neighbor : lights[above])
            {
                if (used.insert(neighbor).second)
                {
                    grid[row][col] = neighbor;
                    break;
                }
            }
        }
    }

    std::unordered_map<int, Point> pos;
    for (int row = 0; row < n; ++row)
    {
        for (int col = 0; col < n; ++col)
        {
            pos[grid[row][col]] = {row, col};
        }
    }

    // solve the 2D affine mapping from grid indices (r, c) to world coordinates
    // (x, y) using the three known reference nodes: 1 -> (47, 30), 2 -> (29,
    // 59), 3 -> (56, 35)
    const auto [r1, c1] = pos[1];
    const auto [r2, c2] = pos[2];
    const auto [r3, c3] = pos[3];

    constexpr std::int64_t x1 = 47, y1 = 30;
    constexpr std::int64_t x2 = 29, y2 = 59;
    constexpr std::int64_t x3 = 56, y3 = 35;

    const std::int64_t dr12 = r2 - r1, dc12 = c2 - c1;
    const std::int64_t dx12 = x2 - x1, dy12 = y2 - y1;

    const std::int64_t dr13 = r3 - r1, dc13 = c3 - c1;
    const std::int64_t dx13 = x3 - x1, dy13 = y3 - y1;

    const std::int64_t det = dr12 * dc13 - dc12 * dr13;

    // basis vectors for one step in row (u) and one step in column (v)
    const std::int64_t ux = (dx12 * dc13 - dc12 * dx13) / det;
    const std::int64_t uy = (dy12 * dc13 - dc12 * dy13) / det;

    const std::int64_t vx = (dr12 * dx13 - dx12 * dr13) / det;
    const std::int64_t vy = (dr12 * dy13 - dy12 * dr13) / det;

    const auto [r_target, c_target] = pos[2026];
    const std::int64_t final_x =
        x1 + (r_target - r1) * ux + (c_target - c1) * vx;
    const std::int64_t final_y =
        y1 + (r_target - r1) * uy + (c_target - c1) * vy;

    std::println("Coordinates of 2026: {},{}", final_x, final_y);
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
