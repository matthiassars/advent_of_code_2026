/*
      //\\
     // o\\   Advent of Code 2026
     //  \\   December 5th
    // o  \\
    //o   \\  solution by matthiassars
   // oo o \\
      //\\
*/

#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <ranges>
#include <print>
#include <format>
#include <set>
#include <numeric>
#include <functional>

int main(int, char **argv)
{
    std::ifstream file(argv[1]);
    std::vector<std::function<int(int)>> ops;
    std::string descr;
    while (file >> descr)
    {
        if (descr.size() == 3)
        {
            int a = descr[1] - '0';
            ops.emplace_back([a](int x)
                             { return x * 10 + a; });
        }
        else if (descr[1] == '*')
        {
            int a = descr[2] - '0';
            ops.emplace_back([a](int x)
                             { return x * a; });
        }
        else if (descr[1] == '/')
        {
            int a = descr[2] - '0';
            ops.emplace_back([a](int x)
                             { return x / a; });
        }
        else if (descr[3] == '>')
        {
            char a = descr[1];
            char b = descr[4];
            ops.emplace_back([a, b](int x)
                             {
                                std::string s = std::to_string(x);
                                std::ranges::replace(s, a, b);
                                return std::stoi(s); });
        }
        else if (descr == "[oct]")
            ops.emplace_back([](int x)
                             { return std::stoi(std::format("{:o}", x)); });
        else if (descr == "[bksp]")
            ops.emplace_back([](int x)
                             { return x / 10; });
    }

    std::set<int> nums = {0};
    for (int i : std::views::iota(0))
    {
        std::set<int> nums_new;
        for (int n : nums)
        {
            for (auto &op : ops)
            {
                int n_new = op(n);
                if (n_new < 10000)
                    nums_new.insert(n_new);
            }
        }

        if (i == 3)
            std::println("{}", std::accumulate(nums.begin(), nums.end(), 0));
        if (std::ranges::includes(nums, nums_new))
        {
            std::println("{}", std::accumulate(nums.begin(), nums.end(), 0));
            return 0;
        }
        nums.merge(nums_new);
    }
}
