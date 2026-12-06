/*
      //\\
     //  \\   Advent of Code 2026
     //o \\   December 4th
    //o  o\\
    //    \\  solution by matthiassars
   //  o   \\
      //\\
*/

#include <algorithm>
#include <fstream>
#include <print>
#include <ranges>
#include <string>
#include <vector>

int min_instructions(const std::string &code)
{
    int len = code.length();
    for (int l : std::views::iota(1, len))
    {
        if (std::ranges::all_of(
                std::views::iota(0, len - l), [&](int i)
                { return std::ranges::all_of(
                      std::views::iota(i + l, len) | std::views::stride(l), [&](int j)
                      { return code[i] == code[j] || code[i] == '?' || code[j] == '?'; }); }))
            return l;
    }
    return len;
}

int main(int, char **argv)
{
    std::ifstream file(argv[1]);
    std::string line;
    std::vector<std::string> codes;
    while (std::getline(file, line))
        codes.push_back(line);

    int total = 0;
    for (const std::string &code : codes)
    {
        int n = min_instructions(code);
        total += n;
    }
    std::println("{}", total);

    std::string code2 = codes | std::views::join | std::ranges::to<std::string>();
    std::println("{}", min_instructions(code2));
}
