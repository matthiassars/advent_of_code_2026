/*
      //\\
     // o\\   Advent of Code 2026
     //  \\   December 2nd
    //o  o\\
    //o   \\  solution by matthiassars
   //    o \\
      //\\
*/

#include <print>
#include <fstream>
#include <string>
#include <map>

constexpr std::string_view COLORS = "roygbv";
constexpr std::string_view COLORS_R = "rvbgyo";

void compute_dist(std::string waypoints)
{
    int total_dist = 0;
    int curr = 0;
    for (char c : waypoints)
    {
        int dist = COLORS.find(c) - curr;
        if (dist <= 0)
            dist += 6;
        total_dist += dist;
        curr = COLORS.find(c);
    }
    std::println("{}", total_dist);
}

int main(int, char **argv)
{
    std::ifstream file(argv[1]);
    std::string waypoints;
    std::getline(file, waypoints);

    compute_dist(waypoints);

    std::map<char, int> counts;
    for (char c : waypoints)
        counts[c]++;
    std::string waypoints2;
    for (char c : COLORS_R)
        waypoints2.append(counts[c], c);
    compute_dist(waypoints2);
}
