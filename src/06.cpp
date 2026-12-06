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
    for (const auto &[k, v] : conn)
    {
        if (v.size() == 2)
        {
            grid[0][0] = k;
            break;
        }
    }
    bool first = true;
    for (const auto &[k, v] : conn)
    {
        if (v.size() == 3 && v.contains(grid[0][0]))
        {
            grid[!first][first] = k;
            first = false;
        }
    }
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
    for (int i : std::views::iota(1, s))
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
    std::println("{}", grid[s / 2][s / 2]);
}