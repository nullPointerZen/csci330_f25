#include <vector>
#include <iostream>
#include <string>

struct Student {
    std::string name;
    std::vector<double> grades;
    
    // Calculate average grade using iterators
    double calculate_average() const {
        double sum = 0.0;
        for (auto it = grades.begin(); it != grades.end(); ++it) {
            sum += *it;
        }
        return grades.empty() ? 0.0 : sum / grades.size();
    }
};

int main() {
    std::vector<Student> class_roster{
        {"Alice", {85.0, 92.0, 78.0, 95.0}},
        {"Bob", {88.0, 76.0, 92.0, 85.0}},
        {"Charlie", {92.0, 88.0, 95.0, 90.0}}
    };
    
    // 1. Print each student's name and average grade
    std::cout << "Student averages:\n";
    for (const auto& student : class_roster) {
        std::cout << student.name << ": " << student.calculate_average() << "\n";
    }

    // 2. Find the student with the highest average
    auto best_it = class_roster.begin();
    for (auto it = class_roster.begin(); it != class_roster.end(); ++it) {
        if (it->calculate_average() > best_it->calculate_average()) {
            best_it = it;
        }
    }
    std::cout << "Top student: " << best_it->name 
              << " with average " << best_it->calculate_average() << "\n";

    // 3. Count how many students have an average above 85.0
    size_t count_above_85 = 0;
    for (auto it = class_roster.begin(); it != class_roster.end(); ++it) {
        if (it->calculate_average() > 85.0) {
            ++count_above_85;
        }
    }
    std::cout << "Students with average above 85: " << count_above_85 << "\n";
    
    return 0;
}