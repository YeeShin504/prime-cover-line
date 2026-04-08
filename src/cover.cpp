#include "cover.hpp"
#include "ortools/linear_solver/linear_solver.h"

namespace ops = operations_research;

std::set<std::vector<int>> getCover(std::vector<int> &nums)
{
    std::set<std::vector<int>> cover;

    // Trivial line when there is only a single point
    std::vector<int> trivial_line(nums.size(), 0);
    trivial_line[0] = 1;
    cover.insert(trivial_line);
    // Generate all possible pairs of points and the lines they define
    for (int i = 0; i < nums.size(); i++)
    {
        Point p1 = {i, nums[i]};
        for (int j = 0; j < i; j++)
        {
            Point p2 = {j, nums[j]};
            Line line(p1, p2);
            std::vector<int> line_points(nums.size(), 0);
            for (int row = 0; row < nums.size(); row++)
            {
                if (line.includes({row, nums[row]}))
                {
                    line_points[row] = 1;
                }
            }
            cover.insert(line_points);
        }
    }
    return cover;
}

std::optional<std::vector<std::vector<int>>> solveMinimumCover(const std::set<std::vector<int>> &cover, int lower_bound)
{
    // Use the HiGHS solver for Mixed Integer Programming (faster for set cover)
    std::unique_ptr<ops::MPSolver> solver(ops::MPSolver::CreateSolver("HIGHs"));
    if (!solver)
    {
        return std::nullopt;
    }

    // Create binary variables for each line
    std::vector<const std::vector<int> *> lines;
    std::vector<const ops::MPVariable *> line_vars(cover.size());
    int index = 0;
    for (const std::vector<int> &line : cover)
    {
        lines.push_back(&line);
        line_vars[index++] = solver->MakeBoolVar("line_" + std::to_string(index));
    }

    // Create constraints to ensure each point is covered by at least one line'
    int num_points = cover.begin()->size();
    for (int i = 0; i < num_points; i++)
    {
        ops::MPConstraint *constraint = solver->MakeRowConstraint(1, solver->infinity(), "cover_point_" + std::to_string(i));
        index = 0;
        for (const std::vector<int> &line : cover)
        {
            if (line[i] == 1)
            {
                constraint->SetCoefficient(line_vars[index], 1);
            }
            index++;
        }
    }

    // Create the objective function to minimize the number of lines used
    ops::MPObjective *objective = solver->MutableObjective();
    for (const ops::MPVariable *var : line_vars)
    {
        objective->SetCoefficient(var, 1);
    }
    objective->SetMinimization();

    // If a lower bound is provided, add a constraint: sum(line_vars) >= lower_bound
    if (lower_bound > 0)
    {
        ops::MPConstraint *lb_constraint = solver->MakeRowConstraint(lower_bound, solver->infinity(), "lower_bound_lines");
        for (const ops::MPVariable *var : line_vars)
        {
            lb_constraint->SetCoefficient(var, 1);
        }
    }

    const ops::MPSolver::ResultStatus result_status = solver->Solve();
    if (result_status != ops::MPSolver::OPTIMAL)
    {
        return std::nullopt;
    }

    std::vector<std::vector<int>> selected_lines;
    for (int i = 0; i < line_vars.size(); i++)
    {
        if (line_vars[i]->solution_value() != 1)
            continue;
        std::vector<int> indexes;
        for (int j = 0; j < num_points; j++)
        {
            if (lines[i]->at(j) != 1)
                continue;

            indexes.push_back(j);
        }
        selected_lines.push_back(indexes);
    }
    return selected_lines;
}