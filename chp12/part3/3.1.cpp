#include <iostream>
#include <vector>
#include <string>
#include <variant>
#include <tuple>
#include <optional>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cassert>

using DataPoint = std::variant<int, double, std::string>;
using ProcessingResult = std::tuple<size_t, size_t, double>; // processed_count, error_count, processing_time_ms
using DataSummary = std::tuple<std::optional<double>, std::optional<double>, size_t>; // min, max, count

class TimedOperation {
private:
    std::chrono::steady_clock::time_point start_time;
    std::string operation_name;

public:
    TimedOperation(const std::string& name)
        : operation_name(name), start_time(std::chrono::steady_clock::now()) {}

    ~TimedOperation() {
        double ms = elapsed_ms();
        std::cout << operation_name << " completed in " << std::fixed << std::setprecision(2) << ms << " ms\n";
    }

    double elapsed_ms() const {
        auto end_time = std::chrono::steady_clock::now();
        return std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(end_time - start_time).count();
    }
};

class DataAnalyzer {
private:
    std::vector<DataPoint> data;

public:
    void add_data_point(const DataPoint& point) {
        data.push_back(point);
    }

    void load_from_strings(const std::vector<std::string>& raw_data) {
        for (const auto& str : raw_data) {
            try {
                size_t idx;
                int i = std::stoi(str, &idx);
                if (idx == str.size()) {
                    data.emplace_back(i);
                    continue;
                }
            } catch (...) {}

            try {
                size_t idx;
                double d = std::stod(str, &idx);
                if (idx == str.size()) {
                    data.emplace_back(d);
                    continue;
                }
            } catch (...) {}

            data.emplace_back(str);
        }
    }

    ProcessingResult process_data() {
        TimedOperation timer("Data processing");
        size_t processed = data.size();
        size_t errors = 0; // Conversion errors handled during loading
        double time_ms = timer.elapsed_ms();
        return {processed, errors, time_ms};
    }

    DataSummary calculate_numeric_summary() {
        std::vector<double> numeric;
        for (const auto& dp : data) {
            std::visit([&](const auto& val) {
                using T = std::decay_t<decltype(val)>;
                if constexpr (std::is_same_v<T, int> || std::is_same_v<T, double>) {
                    numeric.push_back(static_cast<double>(val));
                }
            }, dp);
        }

        if (numeric.empty()) return {std::nullopt, std::nullopt, 0};

        auto [min_it, max_it] = std::minmax_element(numeric.begin(), numeric.end());
        return {*min_it, *max_it, numeric.size()};
    }

    template<typename T>
    std::vector<T> get_data_of_type() {
        std::vector<T> result;
        for (const auto& dp : data) {
            if (auto val = std::get_if<T>(&dp)) {
                result.push_back(*val);
            }
        }
        return result;
    }

    std::optional<std::string> export_summary() {
        auto [min_val, max_val, count] = calculate_numeric_summary();
        auto strings = get_data_of_type<std::string>();

        std::ostringstream oss;
        oss << "Data Analysis Summary\n"
            << "====================\n"
            << "Total data points: " << data.size() << "\n"
            << "Numeric values: " << count;
        if (min_val && max_val) {
            oss << " (min: " << std::fixed << std::setprecision(5) << *min_val
                << ", max: " << *max_val << ")";
        }
        oss << "\nString values: " << strings.size() << "\n";

        auto [_, __, time_ms] = process_data();
        oss << "Processing time: " << std::fixed << std::setprecision(2) << time_ms << " ms";

        return oss.str();
    }
};

int main() {
    DataAnalyzer analyzer;

    std::vector<std::string> raw_data = {
        "42", "3.14159", "hello", "99", "2.71828", "invalid_num", "world"
    };

    analyzer.load_from_strings(raw_data);

    auto [processed, errors, time_ms] = analyzer.process_data();
    auto [min_val, max_val, numeric_count] = analyzer.calculate_numeric_summary();

    assert(processed == 7);
    assert(errors == 0);
    assert(time_ms > 0);

    assert(min_val.has_value() && *min_val == 2.71828);
    assert(max_val.has_value() && *max_val == 99);
    assert(numeric_count == 4);

    auto strings = analyzer.get_data_of_type<std::string>();
    assert(strings.size() == 3);

    auto summary = analyzer.export_summary();
    assert(summary.has_value());
    std::cout << "\n" << *summary << "\n";

    return 0;
}
