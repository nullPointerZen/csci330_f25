#include <tuple>
#include <string>
#include <cassert>
#include <iostream>
#include <sstream>
#include <iomanip>

using StudentRecord = std::tuple<std::string, int, double>; // name, age, gpa

class StudentManager {
public:
    // Create a student record
    static StudentRecord create_student(const std::string& name, int age, double gpa) {
        return std::make_tuple(name, age, gpa);
    }

    // Extract student information
    static std::string get_name(const StudentRecord& student) {
        return std::get<0>(student);
    }

    static int get_age(const StudentRecord& student) {
        return std::get<1>(student);
    }

    static double get_gpa(const StudentRecord& student) {
        return std::get<2>(student);
    }

    // Format student information as a string
    static std::string format_student(const StudentRecord& student) {
        std::ostringstream oss;
        oss << get_name(student) << " (" << get_age(student) << ") - GPA: " << std::fixed << std::setprecision(2) << get_gpa(student);
        return oss.str();
    }
};

int main() {
    auto student = StudentManager::create_student("Alice Johnson", 20, 3.75);

    // Assertions
    assert(StudentManager::get_name(student) == "Alice Johnson");
    assert(StudentManager::get_age(student) == 20);
    assert(StudentManager::get_gpa(student) == 3.75);
    assert(StudentManager::format_student(student) == "Alice Johnson (20) - GPA: 3.75");

    // Visible output
    std::cout << "Name: " << StudentManager::get_name(student) << "\n";
    std::cout << "Age: " << StudentManager::get_age(student) << "\n";
    std::cout << "GPA: " << StudentManager::get_gpa(student) << "\n";
    std::cout << "Formatted: " << StudentManager::format_student(student) << "\n";

    std::cout << "All tests passed successfully.\n";
    return 0;
}