#include <iostream>
#include <vector>

#include "ortools/linear_solver/linear_solver.h"

#include "primes.hpp"
#include "cover.hpp"
#include "json_writer.hpp"

namespace ops = operations_research;

int main(int argc, char *argv[])
{
    int start_index = 0;
    int num_primes = 100;
    std::string output_path = "cover_results.jsonl";
    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if ((arg == "--start-index" || arg == "-s") && i + 1 < argc)
        {
            try
            {
                start_index = std::stoi(argv[++i]);
            }
            catch (const std::exception &e)
            {
                std::cerr << "Invalid value for --start-index: " << argv[i] << std::endl;
                return 1;
            }
        }
        else if ((arg == "--num-primes" || arg == "-n") && i + 1 < argc)
        {
            try
            {
                num_primes = std::stoi(argv[++i]);
            }
            catch (const std::exception &e)
            {
                std::cerr << "Invalid value for --num-primes: " << argv[i] << std::endl;
                return 1;
            }
        }
        else if ((arg == "--output" || arg == "-o") && i + 1 < argc)
        {
            output_path = argv[++i];
        }
        else if (arg == "--help" || arg == "-h")
        {
            std::cout << "Usage: " << argv[0] << " [--start-index I] [--num-primes N] [--output PATH]" << std::endl;
            std::cout << "  -s, --start-index I  Start index of primes (default: 0)" << std::endl;
            std::cout << "  -n, --num-primes N   Number of primes to generate (default: 100)" << std::endl;
            std::cout << "  -o, --output PATH    Output path for JSON results (default: cover_results.json)" << std::endl;
            std::cout << "  -h, --help           Show this help message" << std::endl;
            return 0;
        }
    }

    std::vector<uint64_t> bigPrimes = getPrimes((uint64_t)num_primes);
    std::vector<int> primes(bigPrimes.begin(), bigPrimes.end());
    std::ofstream out(output_path);
    if (!out.is_open())
    {
        std::cerr << "Failed to open output file: " << output_path << std::endl;
        return 1;
    }
    std::vector<std::vector<int>> prev_solution;
    for (int i = std::max(0, start_index); i < num_primes; i++)
    {
        std::cout << primes[i] << std::endl;
        std::vector<int> nums(primes.begin(), primes.begin() + i + 1);
        std::set<std::vector<int>> cover = getCover(nums);
        // Use previous solution as a hint
        std::optional<std::vector<std::vector<int>>> result = solveMinimumCover(cover, prev_solution);
        if (result)
        {
            int min_cover = static_cast<int>(result->size());
            std::cout << "Minimum cover size for first " << i + 1 << " primes: " << min_cover << std::endl;
            CoverResult res{
                i + 1,
                primes[i],
                min_cover,
                *result};
            write_result_to_jsonl(res, nums, out);
            prev_solution = *result;
        }
        else
        {
            std::cout << "Failed to solve minimum cover for first " << i + 1 << " primes." << std::endl;
        }
    }
    out.close();
    return 0;
}