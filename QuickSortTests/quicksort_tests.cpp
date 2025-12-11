#include "pch.h"
#include "../QuickSortLab/quicksort.h"
#include <vector>
#include <algorithm>
#include <random>
#include <string>
#include <numeric>
#include <memory>

using namespace sorting;

TEST(QuickSortTest, EmptyArray) {
    std::vector<int> arr;
    sort(arr.data(), arr.data() + arr.size(), [](int a, int b) { return a < b; });
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(QuickSortTest, SingleElement) {
    std::vector<int> arr = { 42 };
    sort(arr.data(), arr.data() + arr.size(), [](int a, int b) { return a < b; });
    EXPECT_EQ(arr.size(), 1);
    EXPECT_EQ(arr[0], 42);
}

TEST(QuickSortTest, AlreadySorted) {
    std::vector<int> arr = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    auto sorted = arr;
    sort(arr.data(), arr.data() + arr.size(), [](int a, int b) { return a < b; });
    EXPECT_EQ(arr, sorted);
}

TEST(QuickSortTest, ReverseSorted) {
    std::vector<int> arr = { 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 };
    sort(arr.data(), arr.data() + arr.size(), [](int a, int b) { return a < b; });
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(QuickSortTest, RandomArray) {
    std::vector<int> arr(1000);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(-10000, 10000);

    for (int& val : arr) {
        val = dis(gen);
    }

    sort(arr.data(), arr.data() + arr.size(), [](int a, int b) { return a < b; });
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(QuickSortTest, AllEqualElements) {
    std::vector<int> arr(100, 42);
    sort(arr.data(), arr.data() + arr.size(), [](int a, int b) { return a < b; });

    for (int val : arr) {
        EXPECT_EQ(val, 42);
    }
}

TEST(QuickSortTest, CustomComparator) {
    std::vector<int> arr = { 5, 1, 4, 2, 3 };
    sort(arr.data(), arr.data() + arr.size(), [](int a, int b) { return a > b; });

    for (size_t i = 1; i < arr.size(); ++i) {
        EXPECT_GE(arr[i - 1], arr[i]);
    }
}

TEST(QuickSortTest, Strings) {
    std::vector<std::string> arr = { "banana", "apple", "cherry", "date" };
    sort(arr.data(), arr.data() + arr.size(),
        [](const std::string& a, const std::string& b) { return a < b; });

    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

struct Person {
    std::string name;
    int age;

    Person(std::string n, int a) : name(std::move(n)), age(a) {}
};

TEST(QuickSortTest, CustomType) {
    std::vector<Person> people = {
        {"Alice", 30},
        {"Bob", 25},
        {"Charlie", 35},
        {"David", 20}
    };

    sort(people.data(), people.data() + people.size(),
        [](const Person& a, const Person& b) { return a.age < b.age; });

    for (size_t i = 1; i < people.size(); ++i) {
        EXPECT_LE(people[i - 1].age, people[i].age);
    }
}

TEST(QuickSortTest, LargeArray) {
    const size_t SIZE = 100000;
    std::vector<int> arr(SIZE);
    std::iota(arr.rbegin(), arr.rend(), 0);

    sort(arr.data(), arr.data() + arr.size(), [](int a, int b) { return a < b; });
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(QuickSortTest, TwoElements) {
    std::vector<int> arr = { 2, 1 };
    sort(arr.data(), arr.data() + arr.size(), [](int a, int b) { return a < b; });
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
}

TEST(QuickSortTest, ThreeElements) {
    std::vector<int> arr = { 3, 1, 2 };
    sort(arr.data(), arr.data() + arr.size(), [](int a, int b) { return a < b; });
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(QuickSortTest, Duplicates) {
    std::vector<int> arr = { 3, 1, 2, 1, 3, 2, 1 };
    sort(arr.data(), arr.data() + arr.size(), [](int a, int b) { return a < b; });
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(QuickSortTest, MoveOnlyType) {
    std::vector<std::unique_ptr<int>> arr;
    for (int i = 0; i < 10; ++i) {
        arr.push_back(std::make_unique<int>(9 - i));
    }

    sort(arr.data(), arr.data() + arr.size(),
        [](const std::unique_ptr<int>& a, const std::unique_ptr<int>& b) {
            return *a < *b;
        });

    for (size_t i = 1; i < arr.size(); ++i) {
        EXPECT_LE(*arr[i - 1], *arr[i]);
    }
}