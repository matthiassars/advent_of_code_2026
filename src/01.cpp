/*
      //\\
     // o\\   Advent of Code 2026
     //o \\   December 1st
    //  o \\
    // o  \\  solution by matthiassars
   // o   o\\
      //\\
*/

#include <fstream>
#include <ranges>
#include <vector>
#include <print>
#include <algorithm>
#include <map>

int main(int, char **argv)
{
    std::ifstream file(argv[1]);
    std::string line;
    std::vector<int> nums;
    while (std::getline(file, line))
        nums.push_back(std::stoi(line));

    std::map<int, int> counts;
    for (int x : nums)
        counts[x]++;
    std::vector<std::pair<int, int>> freq(counts.begin(), counts.end());
    std::ranges::stable_sort(freq, std::less{}, &std::pair<int, int>::second);

    int s = freq.size();
    std::println("{}", freq[s - 1].first * freq[s - 2].first * freq[s - 3].first);
    std::println("{}", freq[0].first * freq[1].first * freq[2].first);
}
