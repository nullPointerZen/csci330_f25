#include <iostream>
#include <string>
#include <cctype>

bool is_valid_password(const std::string& password) {
    // Rule 1: At least 8 characters
    if (password.length() < 8) return false;

    bool has_upper = false;
    bool has_lower = false;
    bool has_digit = false;

    // Check each character
    for (char ch : password) {
        if (std::isupper(static_cast<unsigned char>(ch))) has_upper = true;
        if (std::islower(static_cast<unsigned char>(ch))) has_lower = true;
        if (std::isdigit(static_cast<unsigned char>(ch))) has_digit = true;
    }

    return has_upper && has_lower && has_digit;
}

bool is_palindrome(const std::string& text) {
    std::string cleaned;
    
    // Remove spaces and convert to lowercase
    for (char ch : text) {
        if (!std::isspace(static_cast<unsigned char>(ch))) {
            cleaned += std::tolower(static_cast<unsigned char>(ch));
        }
    }

    // Compare forwards and backwards
    int left = 0;
    int right = cleaned.length() - 1;
    while (left < right) {
        if (cleaned[left] != cleaned[right]) return false;
        left++;
        right--;
    }
    return true;
}

int main() {
    // Test passwords
    std::cout << "Password1: " << (is_valid_password("Password1") ? "Valid" : "Invalid") << std::endl;
    std::cout << "weak: " << (is_valid_password("weak") ? "Valid" : "Invalid") << std::endl;
    
    // Test palindromes
    std::cout << "racecar: " << (is_palindrome("racecar") ? "Palindrome" : "Not palindrome") << std::endl;
    std::cout << "hello: " << (is_palindrome("hello") ? "Palindrome" : "Not palindrome") << std::endl;
    
    return 0;
}