#ifndef COVER_HPP
#define COVER_HPP

#include <optional>
#include <set>
#include <vector>

struct Point
{
    int x, y;
};

struct Line
{
    Point p1, p2;

    Line(Point a, Point b) : p1(a), p2(b) {}

    bool includes(Point p)
    {
        return (p.x - p1.x) * (p2.y - p1.y) == (p.y - p1.y) * (p2.x - p1.x);
    }
};

std::set<std::vector<int>> getCover(std::vector<int> &nums);
std::optional<std::vector<std::vector<int>>> solveMinimumCover(const std::set<std::vector<int>> &cover, 
                                               const std::vector<std::vector<int>> &previous_solution = {});
std::optional<std::vector<std::vector<int>>> solveMinimumCoverMathOpt(const std::set<std::vector<int>> &cover, int lower_bound = 0);

#endif