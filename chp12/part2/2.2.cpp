#include <chrono>
#include <functional>
#include <tuple>
#include <string>
#include <optional>
#include <iostream>
#include <iomanip>
#include <limits>

using BenchmarkResult = std::tuple<double, double, double>; // min_time, max_time, avg_time (ms)

class Benchmarker {
public:
    // Run a function multiple times and return timing statistics
    template<typename Func>
    static BenchmarkResult benchmark(Func function, int iterations = 1000) {
        double min_time = std::numeric_limits<double>::max();
        double max_time = 0.0;
        double total_time = 0.0;

        for (int i = 0; i < iterations; ++i) {
            auto start = std::chrono::high_resolution_clock::now();
            function(); // run the function
            auto end = std::chrono::high_resolution_clock::now();

            double duration = std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(end - start).count();
            min_time = std::min(min_time, duration);
            max_time = std::max(max_time, duration);
            total_time += duration;
        }

        double avg_time = total_time / iterations;
        return {min_time, max_time, avg_time};
    }

    // Format benchmark results as a string
    static std::string format_results(const BenchmarkResult& results) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(3);
        oss << "Min: " << std::get<0>(results) << " ms, "
            << "Max: " << std::get<1>(results) << " ms, "
            << "Avg: " << std::get<2>(results) << " ms";
        return oss.str();
    }

    // Compare two benchmark results
    static std::optional<std::string> compare_results(
        const BenchmarkResult& result1,
        const BenchmarkResult& result2,
        const std::string& name1 = "Function 1",
        const std::string& name2 = "Function 2"
    ) {
        double avg1 = std::get<2>(result1);
        double avg2 = std::get<2>(result2);

        std::ostringstream oss;
        oss << std::fixed << std::setprecision(3);

        if (avg1 < avg2) {
            oss << name1 << " is faster than " << name2
                << " by " << (avg2 - avg1) << " ms on average.";
        } else if (avg2 < avg1) {
            oss << name2 << " is faster than " << name1
                << " by " << (avg1 - avg2) << " ms on average.";
        } else {
            oss << name1 << " and " << name2 << " have the same average execution time.";
        }

        return oss.str();
    }
};

// Example usage
int main() {
    auto fast_function = []() {
        int sum = 0;
        for (int i = 0; i < 100; ++i) sum += i;
        return sum;
    };

    auto slow_function = []() {
        int sum = 0;
        for (int i = 0; i < 10000; ++i) sum += i;
        return sum;
    };

    auto fast_results = Benchmarker::benchmark(fast_function, 1000);
    auto slow_results = Benchmarker::benchmark(slow_function, 100);

    std::cout << "Fast function: " << Benchmarker::format_results(fast_results) << "\n";
    std::cout << "Slow function: " << Benchmarker::format_results(slow_results) << "\n";

    auto comparison = Benchmarker::compare_results(fast_results, slow_results, "Fast", "Slow");
    if (comparison) {
        std::cout << *comparison << "\n";
    }

    return 0;
}
