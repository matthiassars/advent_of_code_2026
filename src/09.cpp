/*
      //\\
     //  \\   Advent of Code 2026
     // o\\   December 9th
    //  o \\
    //o   \\  solution by matthiassars
   // o    \\
      //\\
*/

#include <print>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <array>

struct Point
{
    int x;
    int y;
};

constexpr int base_cost(char c)
{
    switch (c)
    {
    case '|':
        return 2;
    case '-':
        return 3;
    case 'F':
        return 5;
    case '7':
        return 7;
    case 'L':
        return 11;
    case 'J':
        return 13;
    default:
        return 0;
    }
}

int main(int, char **argv)
{
    std::ifstream file(argv[1]);
    std::string row;
    std::vector<std::string> board;
    for (std::string line; std::getline(file, row);)
        board.push_back(std::move(row));

    int h = board.size();
    int w = board.size();
    bool done = false;

    auto t_blck = [&](Point p)
    {
        constexpr std::array chars{'#', '-', 'L', 'J'};
        return p.y == 0 || std::ranges::contains(chars, board[p.y - 1][p.x]);
    };
    auto b_blck = [&](Point p)
    {
        constexpr std::array chars{'#', '-', 'F', '7'};
        return p.y == h - 1 || std::ranges::contains(chars, board[p.y + 1][p.x]);
    };
    auto l_blck = [&](Point p)
    {
        constexpr std::array chars{'#', '|', '7', 'J'};
        return p.x == 0 || std::ranges::contains(chars, board[p.y][p.x - 1]);
    };
    auto r_blck = [&](Point p)
    {
        constexpr std::array chars{'#', '|', 'F', 'L'};
        return p.x == w - 1 || std::ranges::contains(chars, board[p.y][p.x + 1]);
    };
    auto t_conn = [&](Point p)
    {
        constexpr std::array chars{'|', 'F', '7'};
        return p.y > 0 && std::ranges::contains(chars, board[p.y - 1][p.x]);
    };
    auto b_conn = [&](Point p)
    {
        constexpr std::array chars{'|', 'L', 'J'};
        return p.y < h - 1 && std::ranges::contains(chars, board[p.y + 1][p.x]);
    };
    auto l_conn = [&](Point p)
    {
        constexpr std::array chars{'-', 'F', 'L'};
        return p.x > 0 && std::ranges::contains(chars, board[p.y][p.x - 1]);
    };
    auto r_conn = [&](Point p)
    {
        constexpr std::array chars{'-', '7', 'J'};
        return p.x < w - 1 && std::ranges::contains(chars, board[p.y][p.x + 1]);
    };

    auto set_tile = [&](Point p, char c)
    {
        board[p.y][p.x] = c;
        done = false;
    };

    auto cost = [&]()
    {
        long total = 0;
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                total += base_cost(board[y][x]) * (1 + 1000 * x + y);
        return total;
    };

    while (!done)
    {
        done = true;
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
            {
                Point p = {x, y};
                if (board[p.y][p.x] == '.')
                {
                    if ((t_conn(p) && b_conn(p)) || (l_blck(p) && r_blck(p)))
                        set_tile(p, '|');
                    if ((l_conn(p) && r_conn(p)) || (t_blck(p) && b_blck(p)))
                        set_tile(p, '-');
                    if ((b_conn(p) && r_conn(p)) || (t_blck(p) && l_blck(p)))
                        set_tile(p, 'F');
                    if ((b_conn(p) && l_conn(p)) || (t_blck(p) && r_blck(p)))
                        set_tile(p, '7');
                    if ((t_conn(p) && r_conn(p)) || (b_blck(p) && l_blck(p)))
                        set_tile(p, 'L');
                    if ((t_conn(p) && l_conn(p)) || (b_blck(p) && r_blck(p)))
                        set_tile(p, 'J');
                }
            }
    }

    for (int y = 0; y < h; y++)
        std::println("    {}", board[y]);
    std::println("{}", cost());
}
