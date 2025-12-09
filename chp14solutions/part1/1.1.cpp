#include <vector>
#include <iostream>

int main() {
    std::vector<int> numbers{10, 20, 30, 40, 50};

    // 1. Print the first element using an iterator
    std::vector<int>::iterator it = numbers.begin();
    std::cout << "First : " << *it << std::endl;

    // 2. Print the last element using an iterator
    std::vector<int>::iterator last = numbers.end() - 1; 
    std::cout << "Last : " << *last << std::endl;

    // 3. Print all elements using a traditional iterator loop
    std::cout << "All : ";
    for (std::vector<int>::iterator iter = numbers.begin(); iter != numbers.end(); ++iter) {
        std::cout << *iter << " ";
    }
    std::cout << std::endl;

    return 0;
}