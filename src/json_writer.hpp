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


void write_result_to_jsonl(const CoverResult &result, const std::vector<int> &nums, std::ofstream &out);

#endif