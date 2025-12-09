#include <vector>
#include <iostream>

int main() {
    std::vector<int> numbers{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    
    // Correct way: use erase() return value to update iterator
    for (auto it = numbers.begin(); it != numbers.end(); ) {
        if (*it % 2 == 0) {
            it = numbers.erase(it);  // erase returns the next valid iterator
        } else {
            ++it;  // only advance if we didn't erase
        }
    }
    
    std::cout << "Odd numbers remaining: ";
    for (const auto& num : numbers) {
        std::cout << num << " ";
    }
    std::cout << "\n";
    
    return 0;
}