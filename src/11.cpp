/*
      //\\
     //  \\   Advent of Code 2026
     //o \\   December 11th
    // ooo\\
    // o  \\  solution by matthiassars
   //o o o \\
      //\\
*/

#include <print>
#include <fstream>
#include <vector>
#include <functional>
#include <climits>

std::function<bool(long, long)> cmp_function(char c)
{
    switch (c)
    {
    case '<':
        return {[](long x, long y)
                { return x < y; }};
    case '>':
        return {[](long x, long y)
                { return x > y; }};
    default:
        return {[](long, long)
                { return true; }};
    }
}

int main(int, char **argv)
{
    std::ifstream file(argv[1]);
    std::string line;
    std::vector<std::function<void(long &)>> instructions;

    while (std::getline(file, line))
    {
        long x = 0;
        long y = 0;
        char cmp = '\0';
        if (std::sscanf(line.c_str(), "acc = acc + %ld if acc %c %ld", &x, &cmp, &y) >= 1)
            instructions.push_back([x, y, cmp](long &acc)
                                   {
                                    if(cmp_function(cmp)(acc, y))
                                        acc = acc + x; });
        else if (std::sscanf(line.c_str(), "acc = %ld - acc if acc %c %ld", &x, &cmp, &y) >= 1)
            instructions.push_back([x, y, cmp](long &acc)
                                   {
                                    if(cmp_function(cmp)(acc, y))
                                        acc = x - acc; });
    }

    auto apply_instructions = [&](long i)
    {
        for (const auto &instr : instructions)
            instr(i);
        return i;
    };

    long i = 2026;
    std::println("{}", apply_instructions(i));
}
