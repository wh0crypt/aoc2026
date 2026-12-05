// day5_1.cpp

#include <algorithm>
#include <cerrno>
#include <cstdint>
#include <format>
#include <fstream>
#include <numeric>
#include <print>
#include <set>
#include <string>
#include <string_view>

enum class OpType
{
    APP,
    MUL,
    DIV,
    REP,
    OCT,
    BKSP
};

struct Op
{
    OpType type = OpType::APP;
    int a = 0;
    int b = 0;

    auto operator<=>(const Op &) const = default;
};

[[nodiscard]] Op parse_op(std::string_view token)
{
    if (token.size() == 1)
    {
        return {OpType::APP, token[0] - '0'};
    }
    if (token == "oct")
    {
        return {OpType::OCT};
    }
    if (token == "bksp")
    {
        return {OpType::BKSP};
    }
    if (token[0] == '*')
    {
        return {OpType::MUL, std::stoi(std::string{token.substr(1)})};
    }
    if (token[0] == '/')
    {
        return {OpType::DIV, std::stoi(std::string{token.substr(1)})};
    }

    // format "a->b" (single-digit replacement)
    return {OpType::REP, token[0] - '0', token[3] - '0'};
}

[[nodiscard]] int exec_op(int current_val, const Op &op)
{
    switch (op.type)
    {
        case OpType::APP:
            return current_val * 10 + op.a;
        case OpType::MUL:
            return current_val * op.a;
        case OpType::DIV:
            return current_val / op.a;
        case OpType::REP:
        {
            std::string num = std::to_string(current_val);
            std::ranges::replace(
                num,
                static_cast<char>(op.a + '0'),
                static_cast<char>(op.b + '0')
            );
            return std::stoi(num);
        }
        case OpType::OCT:
            return std::stoi(std::format("{:o}", current_val));
        case OpType::BKSP:
            return current_val / 10;
    }

    return current_val;
}

void solve(std::ifstream &in_file)
{
    std::set<Op> ops;
    for (std::string chunk; std::getline(in_file, chunk, ']');)
    {
        const std::size_t open = chunk.find('[');
        if (open != std::string::npos)
        {
            ops.insert(parse_op(std::string_view{chunk}.substr(open + 1)));
        }
    }

    std::set<int> current = {0};
    std::set<int> visited = {0};

    // 3-step BFS from 0
    for (int step = 0; step < 3; ++step)
    {
        std::set<int> next_level;
        for (int n : current)
        {
            for (const Op &op : ops)
            {
                const int res = exec_op(n, op);
                if (visited.insert(res).second)
                {
                    next_level.insert(res);
                }
            }
        }

        current = std::move(next_level);
    }

    const std::uint64_t sum =
        std::accumulate(visited.begin(), visited.end(), 0ULL);
    std::println("Sum of all possible numbers: {}", sum);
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
