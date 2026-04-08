#include <iostream>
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

std::optional<std::vector<std::vector<int>>> solveMinimumCover(const std::set<std::vector<int>> &cover, const std::vector<std::vector<int>> &previous_solution)
{
    // Try solvers in order of preference: SCIP > CBC > SAT
    std::vector<std::string> solvers = {"SCIP", "CBC", "SAT"};
    std::unique_ptr<ops::MPSolver> solver;
    for (const auto &solver_name : solvers)
    {
        solver = std::unique_ptr<ops::MPSolver>(ops::MPSolver::CreateSolver(solver_name));
        if (solver)
        {
            std::cout << "Using solver: " << solver_name << std::endl;
            break;
        }
    }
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

    // Provide hint if a previous solution is available
    if (!previous_solution.empty())
    {
        std::set<int> covered_in_hint;
        std::vector<int> hint_values(line_vars.size(), 0);

        // Map each line in the previous solution to the best matching line in the current cover
        for (const std::vector<int> &prev_line_points : previous_solution)
        {
            // Try to find a line in the new cover that contains all these points
            for (int i = 0; i < lines.size(); ++i)
            {
                bool matches = true;
                for (int point_idx : prev_line_points)
                {
                    if (lines[i]->at(point_idx) == 0)
                    {
                        matches = false;
                        break;
                    }
                }
                if (matches)
                {
                    hint_values[i] = 1;
                    // Track which points are covered by this hint
                    for (int p = 0; p < num_points; ++p)
                    {
                        if (lines[i]->at(p) == 1)
                            covered_in_hint.insert(p);
                    }
                    break;
                }
            }
        }

        // Ensure the hint is feasible by covering any remaining points (like the new one)
        for (int p = 0; p < num_points; ++p)
        {
            if (covered_in_hint.find(p) == covered_in_hint.end())
            {
                // Find any line that covers this point and add it to the hint
                for (int i = 0; i < lines.size(); ++i)
                {
                    if (lines[i]->at(p) == 1)
                    {
                        hint_values[i] = 1;
                        for (int p2 = 0; p2 < num_points; ++p2)
                        {
                            if (lines[i]->at(p2) == 1)
                                covered_in_hint.insert(p2);
                        }
                        break;
                    }
                }
            }
        }

        std::vector<std::pair<const ops::MPVariable *, double>> hint;
        for (int i = 0; i < line_vars.size(); ++i)
        {
            hint.push_back({line_vars[i], static_cast<double>(hint_values[i])});
        }
        solver->SetHint(hint);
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