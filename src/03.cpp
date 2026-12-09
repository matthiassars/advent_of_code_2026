/*
      //\\
     //  \\   Advent of Code 2026
     // o\\   December 2nd
    //o  o\\
    //    \\  solution by matthiassars
   // o  oo\\
      //\\
*/

#include <print>
#include <fstream>
#include <string>
#include <vector>
#include <ranges>

int main(int, char **argv)
{
    std::ifstream file(argv[1]);
    std::string line;
    std::vector<std::string> map;
    while (std::getline(file, line))
        map.push_back(std::move(line));

    int n = 0;
    int n_rot = 0;
    int h = map.size();
    for (int y : std::views::iota(0, h))
    {
        int w = map[y].length();
        for (int x : std::views::iota(0, w))
        {
            for (int s : std::views::iota(1, std::min(w - x, h - y)))
            {
                if (map[y][x] == '#' && map[y + s][x] == '#' && map[y][x + s] == '#' && map[y + s][x + s] == '#')
                    n++;
            }
            for (int dx : std::views::iota(1, w - x))
            {
                for (int dy : std::views::iota(0, h - y))
                {
                    if (y + dx >= h || x - dy < 0 || y + dx + dy >= h)
                        continue;
                    if (map[y][x] == '#' && map[y + dy][x + dx] == '#' && map[y + dx][x - dy] == '#' && map[y + dx + dy][x + dx - dy] == '#')
                        n_rot++;
                }
            }
        }
    }

    std::println("{}", n);
    std::println("{}", n_rot);
}
