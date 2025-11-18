#include <map>
#include <string>
#include <variant>
#include <optional>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <cassert>

using ConfigValue = std::variant<int, double, std::string, bool>;

class ConfigParser {
private:
    std::map<std::string, std::string> raw_data;

    // Helper: convert string to desired type
    template<typename T>
    std::optional<T> parse(const std::string& value) const {
        std::istringstream iss(value);
        T result;

        if constexpr (std::is_same_v<T, bool>) {
            std::string lower;
            for (char c : value) lower += std::tolower(c);
            if (lower == "true") return true;
            if (lower == "false") return false;
            return std::nullopt;
        } else if constexpr (std::is_same_v<T, std::string>) {
            return value;
        } else {
            iss >> result;
            if (!iss.fail() && iss.eof()) return result;
            return std::nullopt;
        }
    }

public:
    ConfigParser(const std::map<std::string, std::string>& data) : raw_data(data) {}

    // Get a configuration value, attempting to parse it as the requested type
    template<typename T>
    std::optional<T> get_value(const std::string& key) {
        auto it = raw_data.find(key);
        if (it == raw_data.end()) return std::nullopt;
        return parse<T>(it->second);
    }

    // Get a value with a default fallback
    template<typename T>
    T get_value_or(const std::string& key, const T& default_value) {
        auto val = get_value<T>(key);
        return val.has_value() ? *val : default_value;
    }

    // Get all configuration as a map of ConfigValues
    std::map<std::string, ConfigValue> get_all_parsed() {
        std::map<std::string, ConfigValue> parsed;
        for (const auto& [key, value] : raw_data) {
            if (auto v = parse<int>(value)) parsed[key] = *v;
            else if (auto v = parse<double>(value)) parsed[key] = *v;
            else if (auto v = parse<bool>(value)) parsed[key] = *v;
            else parsed[key] = value;
        }
        return parsed;
    }
};

int main() {
    std::map<std::string, std::string> config_data = {
        {"port", "8080"},
        {"host", "localhost"},
        {"timeout", "30.5"},
        {"debug", "true"},
        {"invalid_number", "not_a_number"}
    };

    ConfigParser parser(config_data);

    // Assertions
    assert(parser.get_value<int>("port") == 8080);
    assert(parser.get_value<std::string>("host") == "localhost");
    assert(parser.get_value<double>("timeout") == 30.5);
    assert(!parser.get_value<int>("invalid_number").has_value());
    assert(parser.get_value_or<int>("missing_key", 3000) == 3000);

    // Visual output
    std::cout << "Parsed values:\n";
    std::cout << "  port: " << parser.get_value_or<int>("port", -1) << "\n";
    std::cout << "  host: " << parser.get_value_or<std::string>("host", "unknown") << "\n";
    std::cout << "  timeout: " << parser.get_value_or<double>("timeout", -1.0) << "\n";
    std::cout << "  debug: " << (parser.get_value_or<bool>("debug", false) ? "true" : "false") << "\n";
    std::cout << "  invalid_number (int): " << (parser.get_value<int>("invalid_number").has_value() ? "parsed" : "invalid") << "\n";
    std::cout << "  missing_key (default): " << parser.get_value_or<int>("missing_key", 3000) << "\n";

    // Dump all parsed config
    std::cout << "\nFull parsed configuration:\n";
    auto all = parser.get_all_parsed();
    for (const auto& [key, value] : all) {
        std::cout << "  " << key << ": ";
        std::visit([](const auto& val) {
            if constexpr (std::is_same_v<decltype(val), double>)
                std::cout << std::fixed << std::setprecision(2) << val;
            else if constexpr (std::is_same_v<decltype(val), bool>)
                std::cout << (val ? "true" : "false");
            else
                std::cout << val;
        }, value);
        std::cout << "\n";
    }

    std::cout << "\nAll tests passed successfully.\n";
    return 0;
}