#include "json_writer.hpp"

void write_results_to_json(const std::vector<CoverResult> &results, const std::vector<int> &nums, const std::string &filename)
{
    std::ofstream out(filename);
    out << "[\n";
    for (int i = 0; i < results.size(); i++)
    {
        const CoverResult &res = results[i];
        out << "  {\n";
        out << "    \"row_number\": " << res.row_number << ",\n";
        out << "    \"prime_number\": " << res.prime_number << ",\n";
        out << "    \"number_of_lines\": " << res.number_of_lines << ",\n";
        out << "    \"lines\": [\n";
        for (size_t j = 0; j < res.lines.size(); ++j)
        {
            const std::vector<int> &line = res.lines[j];
            out << "      [";
            for (int k = 0; k < line.size(); ++k)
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
                out << ",";
            out << "\n";
        }
        out << "    ]\n";
        out << "  }";
        if (i + 1 < results.size())
            out << ",";
        out << "\n";
    }
    out << "]\n";
}
