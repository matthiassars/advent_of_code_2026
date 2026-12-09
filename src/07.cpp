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
#include <string>
#include <map>
#include <vector>
#include <set>
#include <numeric>
#include <ranges>
#include <algorithm>

#include <Eigen/Dense>

int main(int, char **argv)
{
    std::vector<std::map<std::string, int>> mtx_m;
    std::vector<int> vec_x;
    std::vector<int> vec_y;

    std::ifstream file(argv[1]);
    std::string line;
    char a_c[7], b_c[7], c_c[7];
    int x, y;
    while (std::getline(file, line))
    {
        const char *s = line.c_str();
        if (std::sscanf(s, "%s is at %d,%d", a_c, &x, &y) == 3)
        {
            // a = {x, y}
            std::string a = a_c;
            mtx_m.push_back({{a, 1}});
            vec_x.push_back(x);
            vec_y.push_back(y);
        }
        else if (std::sscanf(s, "%s is %d,%d from %s", a_c, &x, &y, b_c) == 4)
        {
            // a - b = {x, y}
            std::string a = a_c;
            std::string b = b_c;
            mtx_m.push_back({{a, 1}, {b, -1}});
            vec_x.push_back(x);
            vec_y.push_back(y);
        }
        else if (std::sscanf(s, "%s is between %s and %s", a_c, b_c, c_c) == 3)
        {
            // 2 * a - b - c = {0, 0}
            std::string a = a_c;
            std::string b = b_c;
            std::string c = c_c;
            mtx_m.push_back({{a, 2}, {b, -1}, {c, -1}});
            vec_x.push_back(0);
            vec_y.push_back(0);
        }
    }
    std::vector<std::string> names = mtx_m | std::views::join | std::views::keys | std::ranges::to<std::set>() | std::ranges::to<std::vector>();

    Eigen::MatrixXd mtx(vec_x.size(), names.size());
    Eigen::VectorXd v_x(vec_x.size());
    Eigen::VectorXd v_y(vec_y.size());
    for (auto i : std::views::iota(0uz, vec_y.size()))
    {
        v_x(i) = vec_x[i];
        v_y(i) = vec_y[i];
        for (const auto &[j, name] : names | std::views::enumerate)
            mtx(i, j) = mtx_m[i].contains(name) ? mtx_m[i][name] : 0;
    }
    Eigen::FullPivLU<Eigen::MatrixXd> lu(mtx);
    Eigen::VectorXd x_x = lu.solve(v_x);
    Eigen::VectorXd x_y = lu.solve(v_y);

    for (std::string s : {"SHOVEL", "X"})
    {
        auto it = std::ranges::find(names, s);
        if (it != names.end())
        {
            int i = std::ranges::distance(names.begin(), it);
            std::println("{},{}", x_x(i), x_y(i));
        }
    }
}
