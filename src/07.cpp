/*
      //\\
     //  \\   Advent of Code 2026
     // o\\   December 7th
    //o oo\\
    //oo  \\  solution by matthiassars
   // o    \\
      //\\
*/

#include <print>
#include <fstream>
#include <map>
#include <string>
#include <functional>
#include <array>
#include <vector>

int main(int, char **argv)
{
    std::ifstream file(argv[1]);
    std::map<std::string, std::function<std::array<int, 2>()>> instr;
    std::string line;
    char a_c[7], b_c[7], c_c[7];
    int x, y;
    while (std::getline(file, line))
    {
        const char *s = line.c_str();
        if (std::sscanf(s, "%s is at %d,%d", a_c, &x, &y) == 3)
        {
            std::string a = a_c;
            instr[a] = [&instr, x, y]()
            {
                std::println("     is at {},{}", x, y);
                return std::array{x, y};
            };
        }
        else if (std::sscanf(s, "%s is %d,%d from %s", a_c, &x, &y, b_c) == 4)
        {
            std::string a = a_c;
            std::string b = b_c;
            instr[a] = [&instr, b, x, y]()
            {
                std::println("     is {},{} from {}", x, y, b);
                auto pos_b = instr[b]();
                return std::array{pos_b[0] + x, pos_b[1] + y};
            };
        }
        else if (std::sscanf(s, "%s is between %s and %s", a_c, b_c, c_c) == 3)
        {
            std::string a = a_c;
            std::string b = b_c;
            std::string c = c_c;
            instr[a] = [&instr, b, c]()
            {
                std::println("     is between {} and {}", b, c);
                auto pos_b = instr[b]();
                auto pos_c = instr[c]();
                return std::array{(pos_b[0] + pos_c[0]) / 2, (pos_b[1] + pos_c[1]) / 2};
            };
        }
    }

    auto pos_shovel = instr["SHOVEL"]();
    std::println("{},{}", pos_shovel[0], pos_shovel[1]);
}
