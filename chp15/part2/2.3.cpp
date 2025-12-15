#include <iostream>
#include <string>
#include <map>
#include <regex>

class TemplateEngine {
private:
    std::map<std::string, std::string> variables;
    
public:
    void set_variable(const std::string& name, const std::string& value) {
        variables[name] = value;
    }
    
    std::string render(const std::string& template_text) {
        std::string result = template_text;
        std::regex var_pattern(R"(\{\{(\w+)\}\})");
        std::smatch match;
        
        // Replace all {{variable}} occurrences
        auto begin = result.cbegin();
        auto end = result.cend();
        std::string output;
        while (std::regex_search(begin, end, match, var_pattern)) {
            output.append(match.prefix());
            std::string var_name = match[1].str();
            if (variables.count(var_name)) {
                output.append(variables[var_name]);
            } else {
                output.append(""); // empty if not found
            }
            begin = match.suffix().first;
        }
        output.append(begin, end);
        return output;
    }
    
    std::string render_with_conditionals(const std::string& template_text) {
        std::string result = template_text;

        // Handle {{#if var}}...{{/if}}
        std::regex if_pattern(R"(\{\{#if (\w+)\}\}(.*?)\{\{/if\}\})");
        std::smatch match;
        while (std::regex_search(result, match, if_pattern)) {
            std::string var_name = match[1].str();
            std::string content = match[2].str();
            if (variables.count(var_name) && !variables[var_name].empty()) {
                result.replace(match.position(0), match.length(0), content);
            } else {
                result.replace(match.position(0), match.length(0), "");
            }
        }

        // Handle {{#unless var}}...{{/unless}}
        std::regex unless_pattern(R"(\{\{#unless (\w+)\}\}(.*?)\{\{/unless\}\})");
        while (std::regex_search(result, match, unless_pattern)) {
            std::string var_name = match[1].str();
            std::string content = match[2].str();
            if (!variables.count(var_name) || variables[var_name].empty()) {
                result.replace(match.position(0), match.length(0), content);
            } else {
                result.replace(match.position(0), match.length(0), "");
            }
        }

        // Finally, replace variables inside conditionals
        return render(result);
    }
};

int main() {
    TemplateEngine engine;
    engine.set_variable("name", "Alice");
    engine.set_variable("age", "25");
    engine.set_variable("city", "New York");
    
    std::string basic_template = "Hello {{name}}! You are {{age}} years old and live in {{city}}.";
    std::cout << engine.render(basic_template) << std::endl;
    
    std::string conditional_template =
        "Welcome {{name}}! "
        "{{#if age}}You are {{age}} years old. {{/if}}"
        "{{#unless phone}}Please provide your phone number. {{/unless}}";
    
    std::cout << engine.render_with_conditionals(conditional_template) << std::endl;
    
    return 0;
}