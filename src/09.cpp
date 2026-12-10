/*
      //\\
     //  \\   Advent of Code 2026
     // o\\   December 9th
    //  o \\
    //o   \\  solution by matthiassars
   // o    \\
      //\\
*/

#include <print>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <array>
#include <string_view>
#include <climits>

struct Point
{
    int x;
    int y;

    auto operator<=>(const Point &) const = default;

    friend constexpr Point operator+(Point a, const Point &b)
    {
        return {a.x + b.x, a.y + b.y};
    }
};

const Point R = {1, 0};
const Point L = {-1, 0};
const Point D = {0, 1};
const Point U = {0, -1};

struct Board
{
    std::vector<std::string> board;
    int h, w, n_tiles;

    Board(std::vector<std::string> board)
    {
        this->board = board;

        h = board.size();
        w = board[0].size();

        n_tiles = 0;
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                if (board[y][x] != '#')
                    n_tiles++;
    }

    char c(Point p) { return board[p.y][p.x]; }

    bool u_blck(Point p)
    {
        return p.y == 0 || std::string_view{"#-LJ"}.contains(c(p + U));
    }

    bool d_blck(Point p)
    {
        return p.y == h - 1 || std::string_view{"#-F7"}.contains(c(p + D));
    }

    bool l_blck(Point p)
    {
        return p.x == 0 || std::string_view{"#|7J"}.contains(c(p + L));
    }

    bool r_blck(Point p)
    {
        return p.x == w - 1 || std::string_view{"#|FL"}.contains(c(p + R));
    }

    bool u_conn(Point p)
    {
        return p.y > 0 && std::string_view{"|F7"}.contains(c(p + U));
    }

    bool d_conn(Point p)
    {
        return p.y < h - 1 && std::string_view{"|LJ"}.contains(c(p + D));
    }

    bool l_conn(Point p)
    {
        return p.x > 0 && std::string_view{"-FL"}.contains(c(p + L));
    }

    bool r_conn(Point p)
    {
        return p.x < w - 1 && std::string_view{"-7J"}.contains(c(p + R));
    }

    int n_conn(Point p)
    {
        return u_conn(p) + d_conn(p) + l_conn(p) + r_conn(p);
    }

    int n_blck(Point p)
    {
        return u_blck(p) + d_blck(p) + l_blck(p) + r_blck(p);
    }

    Point other(Point prev, Point middle)
    {
        switch (c(middle))
        {
        case '-':
            return middle + ((prev == middle + L) ? R : L);
        case '|':
            return middle + ((prev == middle + U) ? D : U);
        case 'F':
            return middle + ((prev == middle + D) ? R : D);
        case '7':
            return middle + ((prev == middle + D) ? L : D);
        case 'L':
            return middle + ((prev == middle + U) ? R : U);
        case 'J':
            return middle + ((prev == middle + U) ? L : U);
        default:
            return {-1, -1};
        }
    }

    int loop_len(Point p)
    {
        Point prev = p;
        Point next;
        if (std::string_view{"-FL"}.contains(board[p.y][p.x]))
            next = p + R;
        else if (std::string_view{"|7"}.contains(board[p.y][p.x]))
            next = p + D;
        else
            next = p + L;

        int n = 1;
        while (next != p)
        {
            Point nnext = other(prev, next);
            if (nnext.x == -1)
                return INT_MAX;
            prev = next;
            next = nnext;
            n++;
        }
        return n;
    }

    bool fits(Point p, char c)
    {
        switch (c)
        {
        case '-':
            return !l_blck(p) && !r_blck(p) && !u_conn(p) && !d_conn(p);
        case '|':
            return !u_blck(p) && !d_blck(p) && !l_conn(p) && !r_conn(p);
        case 'F':
            return !d_blck(p) && !r_blck(p) && !u_conn(p) && !l_conn(p);
        case '7':
            return !d_blck(p) && !l_blck(p) && !u_conn(p) && !r_conn(p);
        case 'L':
            return !u_blck(p) && !r_blck(p) && !d_conn(p) && !l_conn(p);
        case 'J':
            return !u_blck(p) && !l_blck(p) && !d_conn(p) && !r_conn(p);
        }
        return false;
    }

    bool simple_solve()
    {
        bool done = false;

        auto set_tile = [&](Point p, char c)
        {
            board[p.y][p.x] = c;
            done = false;
        };

        while (!done)
        {
            done = true;
            for (int y = 0; y < h; y++)
                for (int x = 0; x < w; x++)
                {
                    Point p = {x, y};
                    if (c(p) == '.')
                    {
                        if (n_conn(p) >= 3 || n_blck(p) >= 3)
                            return false;
                        if ((u_conn(p) && d_conn(p)) || (l_blck(p) && r_blck(p)))
                            set_tile(p, '|');
                        else if ((l_conn(p) && r_conn(p)) || (u_blck(p) && d_blck(p)))
                            set_tile(p, '-');
                        else if ((d_conn(p) && r_conn(p)) || (u_blck(p) && l_blck(p)))
                            set_tile(p, 'F');
                        else if ((d_conn(p) && l_conn(p)) || (u_blck(p) && r_blck(p)))
                            set_tile(p, '7');
                        else if ((u_conn(p) && r_conn(p)) || (d_blck(p) && l_blck(p)))
                            set_tile(p, 'L');
                        else if ((u_conn(p) && l_conn(p)) || (d_blck(p) && r_blck(p)))
                            set_tile(p, 'J');
                        if (c(p) != '.' && loop_len(p) < n_tiles)
                            return false;
                    }
                }
        }
        return true;
    }

    bool recursive_solve()
    {
        if (!simple_solve())
            return false;

        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                if (board[y][x] == '.')
                {
                    for (char c : std::string_view{"-|LJ7F"})
                        if (fits({x, y}, c))
                        {
                            Board copy = *this;
                            copy.board[y][x] = c;
                            if (copy.recursive_solve())
                            {
                                board = std::move(copy.board);
                                return true;
                            }
                        }
                    return false;
                }
        return true;
    }

    void print()
    {
        for (int y = 0; y < h; y++)
            std::println("    {}", board[y]);
    }

    long cost()
    {
        constexpr auto base_cost = [](char c)
        {
            switch (c)
            {
            case '|':
                return 2;
            case '-':
                return 3;
            case 'F':
                return 5;
            case '7':
                return 7;
            case 'L':
                return 11;
            case 'J':
                return 13;
            default:
                return 0;
            }
        };

        long total = 0;
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                total += base_cost(board[y][x]) * (1 + 1000 * x + y);
        return total;
    }
};

int main(int, char **argv)
{
    std::ifstream file(argv[1]);
    std::string row;
    std::vector<std::string> board_raw;
    while (std::getline(file, row))
        board_raw.push_back(std::move(row));

    Board board(board_raw);

    board.simple_solve();
    std::println("{}", board.cost());

    board.recursive_solve();
    board.print();
    std::println("{}", board.cost());
}
