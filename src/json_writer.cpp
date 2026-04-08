#include "json_writer.hpp"
#include <iomanip>

void write_result_to_jsonl(const CoverResult &res, const std::vector<int> &nums, std::ofstream &out)
{
    out << "{";
    out << "\"row_number\": " << res.row_number << ", ";
    out << "\"prime_number\": " << res.prime_number << ", ";
    out << "\"number_of_lines\": " << res.number_of_lines << ", ";
    out << "\"lines\": [";
    for (size_t j = 0; j < res.lines.size(); ++j)
    {
        const std::vector<int> &line = res.lines[j];
        out << "[";
        for (size_t k = 0; k < line.size(); ++k)
        {
            int idx = line[k];
            if (idx >= 0 && idx < (int)nums.size())
                out << nums[idx];
            else
                out << "null";
            if (k + 1 < line.size())
                out << ", ";
        }
        out << "]";
        if (j + 1 < res.lines.size())
            out << ", ";
    }
    out << "]}" << std::endl;
}
