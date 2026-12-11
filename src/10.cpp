/*
      //\\
     //  \\   Advent of Code 2026
     // o\\   December 9th
    //o   \\
    //o   \\  solution by matthiassars
   //  o   \\
      //\\
*/

#include <print>
#include <fstream>
#include <string>
#include <string_view>
#include <vector>
#include <array>
#include <algorithm>

struct Point
{
    int x;
    int y;

    auto operator<=>(const Point &) const = default;

    constexpr Point &operator+=(const Point &rhs)
    {
        x += rhs.x;
        y += rhs.y;
        return *this;
    }

    friend constexpr Point operator+(Point lhs, const Point &rhs)
    {
        return lhs += rhs;
    }
};

struct Region
{
    std::vector<std::string> map;
    std::vector<std::vector<int>> dist;
    std::vector<Point> robots;
    int h;
    int w;
    int n_instructions = 0;

    Region(std::vector<std::string> &map)
    {
        this->map = map;
        h = map.size();
        w = map[0].size();
        dist.assign(h, std::vector<int>(w, -1));
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                if (map[y][x] == '@')
                    robots.push_back(Point{x, y});
    }

    char obj(Point p) { return map[p.y][p.x]; }

    void compute_n_instructions(Point p, int d = 0)
    {
        if (dist[p.y][p.x] >= 0 || obj(p) == '#')
            return;
        dist[p.y][p.x] = d;
        if (obj(p) == 'S')
        {
            std::println("        {}", d);
            n_instructions += d;
            return;
        }
        compute_n_instructions(p + Point{1, 0}, d + 1);
        compute_n_instructions(p + Point{-1, 0}, d + 1);
        compute_n_instructions(p + Point{0, 1}, d + 1);
        compute_n_instructions(p + Point{0, -1}, d + 1);
    };
};

int main(int, char **argv)
{
    std::ifstream file(argv[1]);
    std::string row;
    std::vector<Region> regions;
    std::vector<std::string> map;
    while (std::getline(file, row))
    {
        if (row == "")
        {
            regions.push_back(Region(map));
            map.clear();
        }
        else
            map.push_back(std::move(row));
    }
    regions.push_back(Region(map));

    long product = 1;
    for (auto &region : regions)
    {
        for (const auto &robot : region.robots)
            region.compute_n_instructions(robot);
        std::println("    {}", region.n_instructions);
        product *= region.n_instructions;
    }
    std::println("{}", product);
}
