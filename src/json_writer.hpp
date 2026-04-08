#ifndef JSON_WRITER_HPP
#define JSON_WRITER_HPP

#include <string>
#include <vector>
#include <fstream>
#include <sstream>

struct CoverResult
{
    int row_number;
    int prime_number;
    int number_of_lines;
    std::vector<std::vector<int>> lines;
};

void write_results_to_json(const std::vector<CoverResult> &results, const std::vector<int> &nums, const std::string &filename);

#endif