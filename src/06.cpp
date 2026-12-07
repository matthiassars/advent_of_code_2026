/*
      //\\
     //o \\   Advent of Code 2026
     //  \\   December 6th
    // o  \\
    // o o\\  solution by matthiassars
   //o     \\
      //\\
*/

#include <print>
#include <fstream>
#include <map>
#include <set>
#include <vector>
#include <array>
#include <ranges>
#include <algorithm>
#include <cmath>
#include <utility>

void transform(std::array<int, 2> &p, int transf, int s)
{
    if (transf & 0b100)
        std::swap(p[0], p[1]);
    if (transf & 0b010)
        p[1] = s - p[1] - 1;
    if (transf & 0b001)
        p[0] = s - p[0] - 1;
    return;
}

int main(int, char **argv)
{
    std::ifstream file(argv[1]);
    std::string line;
    std::map<int, std::set<int>> conn;
    while (std::getline(file, line))
    {
        std::array<int, 5> i;
        int n = std::sscanf(line.c_str(), "%d-%d,%d,%d,%d", &i[0], &i[1], &i[2], &i[3], &i[4]);
        for (int j : std::views::iota(1, n))
        {
            conn[i[0]].insert(i[j]);
            conn[i[j]].insert(i[0]);
        }
    }

    int s = std::sqrt(conn.size());
    std::vector<std::vector<int>> grid(s, std::vector<int>(s));
    // (0, 0)
    for (const auto &[k, v] : conn)
    {
        if (v.size() == 2)
        {
            grid[0][0] = k;
            break;
        }
    }
    // (1, 0) and (0, 1)
    bool first = true;
    for (const auto &[k, v] : conn)
    {
        if (v.size() == 3 && v.contains(grid[0][0]))
        {
            grid[!first][first] = k;
            first = false;
        }
    }
    // sides (x, 0) and (0, y)
    for (int i : std::views::iota(2, s))
    {
        for (const auto &[k, v] : conn)
        {
            if (v.size() < 4)
            {
                if (v.contains(grid[i - 1][0]) && grid[i - 2][0] != k)
                    grid[i][0] = k;
                else if (v.contains(grid[0][i - 1]) && grid[0][i - 2] != k)
                    grid[0][i] = k;
            }
        }
    }
    // (1, s - 1) and (s - 1, 1)
    for (const auto &[k, v] : conn)
    {
        if (v.size() == 3)
        {
            if (v.contains(grid[0][s - 1]) && (grid[0][s - 2] != k))
                grid[1][s - 1] = k;
            else if (v.contains(grid[s - 1][0]) && (grid[s - 2][0] != k))
                grid[s - 1][1] = k;
        }
    }
    // sides (x, s - 1) and (s - 1, y)
    for (int i : std::views::iota(2, s))
    {
        for (const auto &[k, v] : conn)
        {
            if (v.size() < 4)
            {
                if (v.contains(grid[i - 1][s - 1]) && (i < 2 || grid[i - 2][s - 1] != k))
                    grid[i][s - 1] = k;
                else if (v.contains(grid[s - 1][i - 1]) && (i < 2 || grid[s - 1][i - 2] != k))
                    grid[s - 1][i] = k;
            }
        }
    }
    // inside
    for (auto x : std::views::iota(1, s - 1))
    {
        for (auto y : std::views::iota(1, s - 1))
        {
            for (const auto &[k, v] : conn)
            {
                if (v.contains(grid[x - 1][y]) && v.contains(grid[x][y - 1]) && grid[x - 1][y - 1] != k)
                    grid[x][y] = k;
            }
        }
    }
    // for (const auto &row : grid)
    //     std::println("{}", row);
    std::println("{}", grid[s / 2][s / 2]);

    std::array<std::array<int, 2>, 3> p;
    for (int x : std::views::iota(0, s))
    {
        for (int y : std::views::iota(0, s))
        {
            if (grid[x][y] <= 3)
                p[grid[x][y] - 1] = {x, y};
        }
    }
    // std::array<std::array<int, 2>, 3> q = {{{11, 20}, {10, 22}, {12, 20}}};
    std::array<std::array<int, 2>, 3> q = {{{47, 30}, {29, 59}, {56, 35}}};
    for (int transf : std::views::iota(0, 8))
    {
        std::array<std::array<int, 2>, 3> p_transf = p;
        for (int i : std::views::iota(0, 3))
            transform(p_transf[i], transf, s);
        std::array<int, 2> transl = {q[2][0] - p_transf[2][0], q[2][1] - p_transf[2][1]};
        if (std::ranges::all_of(
                std::views::iota(0, 2), [&](int i)
                { return std::ranges::all_of(
                      std::views::iota(0, 2), [&](int j)
                      { return q[i][j] == p_transf[i][j] + transl[j]; }); }))
        {
            for (int x : std::views::iota(0, s))
            {
                for (int y : std::views::iota(0, s))
                {
                    if (grid[x][y] == 2026)
                    {
                        std::array<int, 2> p2026 = {x, y};
                        transform(p2026, transf, s);
                        std::println("{},{}", p2026[0] + transl[0], p2026[1] + transl[1]);
                        return 0;
                    }
                }
            }
        }
    }
}
