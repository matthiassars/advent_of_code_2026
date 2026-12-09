/*
      //\\
     //  \\   Advent of Code 2026
     //o \\   December 8th
    //    \\
    //o  o\\  solution by matthiassars
   // o    \\
      //\\
*/

#include <fstream>
#include <print>
#include <vector>
#include <ranges>
#include <cmath>

char get_char(std::string &seed, size_t i)
{
    if (i < seed.size())
        return seed[i];
    size_t j = i - seed.size();
    size_t n = floor(sqrt(2 * j + .25) + .5);
    size_t d = j - ((n - 1) * n) / 2;
    return get_char(seed, 2 * n - 2 - d);
};

void find_password(std::string &seed, size_t start, size_t length)
{
    for (size_t i = start - 1; i < start + length - 1; i++)
        std::print("{}", get_char(seed, i));
    std::println("");
}

int main(int, char **argv)
{
    std::ifstream file(argv[1]);
    auto words = std::views::istream<std::string>(file) | std::ranges::to<std::vector>();
    std::string seed = words[1];
    size_t start = std::stoi(words[4]);
    size_t length = std::stoi(words[7]);

    find_password(seed, start, length);
    find_password(seed, start + 100000000000000, length);
}
