#include <iostream>
#include <string>
#include <algorithm> // for transform

int main() {
    // 1. Create a string with your name
    std::string name = "Alice";
    
    // 2. Create a greeting by concatenating "Hello, " with your name
    std::string greeting = "Hello, " + name;
    
    // 3. Add an exclamation mark at the end
    greeting += "!";
    
    // 4. Print the length of the greeting
    std::cout << "Length: " << greeting.length() << std::endl;
    
    // 5. Print the first and last characters
    std::cout << "First: " << greeting.front() << std::endl;
    std::cout << "Last: " << greeting.back() << std::endl;
    
    // 6. Convert to uppercase
    std::transform(greeting.begin(), greeting.end(), greeting.begin(), ::toupper);
    std::cout << greeting << std::endl;
    
    return 0;
}