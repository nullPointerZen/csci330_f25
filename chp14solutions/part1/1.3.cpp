#include <vector>
#include <iostream>

int main() {
    std::vector<int> data{1, 3, 5, 7, 9, 11, 13, 15};
    
    // 1. Print the element at position 3 (should be 7)
    std::vector<int>::iterator it = data.begin() + 3;
    std::cout << "Element at position 3: " << *it << std::endl;

    // 2. Print every other element starting from the beginning
    std::cout << "Every other element: ";
    for (std::vector<int>::iterator iter = data.begin(); iter < data.end(); iter += 2) {
        std::cout << *iter << " ";
    }
    std::cout << std::endl;

    // 3. Print the last 3 elements
    std::cout << "Last 3 elements: ";
    for (std::vector<int>::iterator iter = data.end() - 3; iter != data.end(); ++iter) {
        std::cout << *iter << " ";
    }
    std::cout << std::endl;

    return 0;
}