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
#include <array>
#include <vector>

constexpr auto FREE_SPOTS = std::to_array<std::array<int, 2>>({{4, 1}, {5, 1}, {4, 2}, {5, 2}, {3, 3}, {4, 3}, {5, 3}, {6, 3}, {3, 4}, {4, 4}, {5, 4}, {6, 4}, {2, 5}, {3, 5}, {4, 5}, {5, 5}, {6, 5}, {7, 5}});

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
    for (auto &p : FREE_SPOTS)
    {
        if (dist(gen) == 0)
            xmastree[p[1]][p[0]] = 'o';
    }
    for (auto &ln : xmastree)
        std::println("{}", ln);
}
