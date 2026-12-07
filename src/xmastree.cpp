/*
      //\\
     //o \\   decorate a christmas tree
     // o\\   with balls!
    //    \\
    //o   \\
   //   oo \\
      //\\
*/

#include <string>
#include <print>
#include <random>
#include <algorithm>
#include <vector>
#include <ranges>

int main()
{
    std::mt19937 gen{std::random_device{}()};
    std::uniform_int_distribution<> dist{0, 3};

    std::vector<std::string> xmastree = {
        "   //\\\\   ",
        "  //  \\\\  ",
        "  //  \\\\  ",
        " //    \\\\ ",
        " //    \\\\ ",
        "//      \\\\",
        "   //\\\\   "};
    int h = xmastree.size();
    for (int y : std::views::iota(0, h))
    {
        int w = xmastree[y].size();
        for (int x : std::views::iota(1, w))
        {
            if (xmastree[y][x] == ' ' &&
                std::ranges::any_of(std::views::iota(0, x - 1), [&](int i)
                                    { return xmastree[y][i] == '/'; }) &&
                std::ranges::any_of(std::views::iota(x + 1, w), [&](int i)
                                    { return xmastree[y][i] == '\\'; }))
            {
                if (dist(gen) == 0)
                    xmastree[y][x] = 'o';
            }
        }
    }
    for (auto &ln : xmastree)
        std::println("{}", ln);
}
