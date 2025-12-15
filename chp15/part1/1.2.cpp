#include <iostream>
#include <string>

std::string extract_domain(const std::string& email) {
    // Find the position of '@'
    size_t at_pos = email.find('@');
    if (at_pos != std::string::npos) {
        // Return substring after '@'
        return email.substr(at_pos + 1);
    }
    return ""; // return empty if '@' not found
}

std::string extract_filename(const std::string& path) {
    // Find the position of the last '/'
    size_t slash_pos = path.find_last_of('/');
    if (slash_pos != std::string::npos) {
        // Return substring after last '/'
        return path.substr(slash_pos + 1);
    }
    return path; // if no '/' found, whole string is filename
}

int main() {
    std::string email = "alice.smith@university.edu";
    std::string path = "/home/projects/cpp/main.cpp";
    
    std::cout << "Domain: " << extract_domain(email) << std::endl;
    std::cout << "Filename: " << extract_filename(path) << std::endl;
    
    return 0;
}