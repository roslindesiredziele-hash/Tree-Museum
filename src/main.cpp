#include "Benchmark.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <string>
#include <system_error>
#include <thread>
#include <vector>

#if defined(_WIN32)
#include <windows.h>
#elif defined(__APPLE__)
#include <sys/types.h>
#include <sys/sysctl.h>
#endif

#ifndef TREE_BUILD_TYPE
#define TREE_BUILD_TYPE "unknown"
#endif
#ifndef TREE_CXX_FLAGS
#define TREE_CXX_FLAGS "not supplied"
#endif

namespace {

double quantile(const std::vector<double>& values, double probability)
{
    const double position = probability * static_cast<double>(values.size() - 1);
    const auto lower = static_cast<std::size_t>(position);
    const auto upper = std::min(lower + 1, values.size() - 1);
    const double fraction = position - static_cast<double>(lower);
    return values[lower] + (values[upper] - values[lower]) * fraction;
}

struct Summary
{
    double median;
    double q1;
    double q3;
    double iqr;
};

Summary summarize(std::vector<double> samples)
{
    std::sort(samples.begin(), samples.end());
    const double q1 = quantile(samples, 0.25);
    const double q3 = quantile(samples, 0.75);
    return {quantile(samples, 0.50), q1, q3, q3 - q1};
}

std::string csvField(const std::string& value)
{
    std::string escaped = "\"" ;
    for (char character : value)
    {
        if (character == '"')
        {
            escaped += "\"\"";
        }
        else
        {
            escaped += character;
        }
    }
    escaped += '"';
    return escaped;
}

std::string cpuModel()
{
#if defined(_WIN32)
    const char* value = std::getenv("PROCESSOR_IDENTIFIER");
    return value ? value : "unknown";
#elif defined(__linux__)
    std::ifstream cpuInfo("/proc/cpuinfo");
    std::string line;
    while (std::getline(cpuInfo, line))
    {
        if (line.rfind("model name", 0) == 0)
        {
            const auto separator = line.find(':');
            return separator == std::string::npos ? "unknown" : line.substr(separator + 2);
        }
    }
    return "unknown";
#elif defined(__APPLE__)
    char value[256]{};
    std::size_t size = sizeof(value);
    return sysctlbyname("machdep.cpu.brand_string", value, &size, nullptr, 0) == 0
        ? value : "unknown";
#else
    return "unknown";
#endif
}

const char* operatingSystem()
{
#if defined(_WIN32)
    return "Windows";
#elif defined(__APPLE__)
    return "macOS";
#elif defined(__linux__)
    return "Linux";
#else
    return "unknown";
#endif
}

std::string compilerVersion()
{
#if defined(__clang__)
    return std::string("Clang ") + __clang_version__;
#elif defined(_MSC_VER)
    return std::string("MSVC ") + std::to_string(_MSC_VER);
#elif defined(__GNUC__)
    return std::string("GCC ") + __VERSION__;
#else
    return "unknown";
#endif
}

} // namespace

int main()
{
    constexpr int runs = 20;
    const std::vector<int> sizes{127, 255, 511, 1023, 2047, 4095, 8191, 16383};

    std::error_code directoryError;
    std::filesystem::create_directories("data", directoryError);
    if (directoryError)
    {
        std::cerr << "Cannot create data directory: " << directoryError.message() << '\n';
        return 1;
    }

    std::ofstream output("data/benchmark.csv");
    if (!output)
    {
        std::cerr << "Cannot open data/benchmark.csv\n";
        return 1;
    }

    output << "OS,Compiler,Build,CompilerFlags,CPUModel,LogicalThreads,Seed,Size,"
              "Operation,Height,MedianMs,Q1Ms,Q3Ms,IQRMs\n";

    for (const int size : sizes)
    {
        int bstRandomHeight = 0;
        int bstBalancedHeight = 0;
        int avlHeight = 0;

        struct Operation
        {
            std::string name;
            std::function<double()> measure;
            int* height;
        };

        std::vector<Operation> operations{
            {"BST_random_insert", [&] { return BenchmarkRandomBST(size, bstRandomHeight); }, &bstRandomHeight},
            {"BST_balanced_insert", [&] { return BenchmarkBalancedBST(size, bstBalancedHeight); }, &bstBalancedHeight},
            {"std_set_insert", [&] { return BenchmarkStdSet(size); }, nullptr},
            {"BST_delete", [&] { return BenchmarkDeleteBST(size); }, nullptr},
            {"AVL_insert", [&] { return BenchmarkAVL(size, avlHeight); }, &avlHeight},
            {"AVL_delete", [&] { return BenchmarkDeleteAVL(size); }, nullptr},
            {"std_set_delete", [&] { return BenchmarkDeleteStdSet(size); }, nullptr},
            {"BST_search", [&] { return AverageSearchBST(size, 1); }, nullptr},
            {"AVL_search", [&] { return AverageSearchAVL(size, 1); }, nullptr},
            {"ternary_search", [&] { return AverageSearchTernary(size, 1); }, nullptr},
            {"std_set_search", [&] { return AverageSearchStdSet(size, 1); }, nullptr}
        };

        std::vector<std::vector<double>> samples(operations.size());
        for (int run = 0; run < runs; ++run)
        {
            // Rotate the starting operation each run to reduce systematic order bias.
            for (std::size_t offset = 0; offset < operations.size(); ++offset)
            {
                const std::size_t index = (offset + static_cast<std::size_t>(run)) % operations.size();
                samples[index].push_back(operations[index].measure());
            }
        }

        for (std::size_t index = 0; index < operations.size(); ++index)
        {
            const Summary result = summarize(samples[index]);
            output << csvField(operatingSystem()) << ','
                   << csvField(compilerVersion()) << ','
                   << csvField(TREE_BUILD_TYPE) << ','
                   << csvField(TREE_CXX_FLAGS) << ','
                   << csvField(cpuModel()) << ','
                   << std::thread::hardware_concurrency() << ','
                   << kBenchmarkSeed << ','
                   << size << ','
                   << csvField(operations[index].name) << ',';

            if (operations[index].height)
            {
                output << *operations[index].height;
            }

            output << ',' << std::setprecision(10)
                   << result.median << ',' << result.q1 << ','
                   << result.q3 << ',' << result.iqr << '\n';
        }

        std::cout << "Completed " << size << " elements with "
                  << runs << " interleaved samples per operation.\n";
    }

    return output ? 0 : 1;
}
