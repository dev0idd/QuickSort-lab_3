#include "quicksort.h"
#include <iostream>
#include <vector>

int main() {
    {
        std::vector<int> numbers = { 64, 34, 25, 12, 22, 11, 90 };
        std::cout << "Before sorting: ";
        for (int n : numbers) std::cout << n << " ";
        std::cout << std::endl;

        sorting::sort(numbers.data(), numbers.data() + numbers.size(),
            [](int a, int b) { return a < b; });

        std::cout << "After sorting: ";
        for (int n : numbers) std::cout << n << " ";
        std::cout << std::endl << std::endl;
    }

    {
        std::vector<std::string> words = { "banana", "apple", "cherry", "date" };
        std::cout << "Before sorting: ";
        for (const auto& w : words) std::cout << w << " ";
        std::cout << std::endl;

        sorting::sort(words.data(), words.data() + words.size(),
            [](const std::string& a, const std::string& b) { return a < b; });

        std::cout << "After sorting: ";
        for (const auto& w : words) std::cout << w << " ";
        std::cout << std::endl << std::endl;
    }

    {
        std::vector<double> values = { 3.14, 2.71, 1.41, 1.61 };
        std::cout << "Before sorting (descending): ";
        for (double v : values) std::cout << v << " ";
        std::cout << std::endl;

        sorting::sort(values.data(), values.data() + values.size(),
            [](double a, double b) { return a > b; });

        std::cout << "After sorting (descending): ";
        for (double v : values) std::cout << v << " ";
        std::cout << std::endl;
    }

    return 0;
}