#include "dynamic_array.hpp"

#include <cassert>
#include <iostream>
#include <string>
#include <utility>

int main() {
    // Default construction & push_back growth
    DynamicArray<int> arr;
    assert(arr.empty());
    for (int i = 1; i <= 10; ++i) {
        arr.push_back(i * 10);
    }
    assert(arr.size() == 10);
    assert(arr.at(0) == 10 && arr.at(9) == 100);

    // Copy constructor (deep copy)
    DynamicArray<int> copy_arr(arr);
    copy_arr[0] = 999;
    assert(arr[0] == 10);
    assert(copy_arr[0] == 999);

    // Copy assignment
    DynamicArray<int> assigned_arr;
    assigned_arr = arr;
    assigned_arr[1] = 888;
    assert(arr[1] == 20);
    assert(assigned_arr[1] == 888);

    // Move constructor
    DynamicArray<int> moved_arr(std::move(arr));
    assert(moved_arr.size() == 10);
    assert(moved_arr[0] == 10);
    assert(arr.empty());
    assert(arr.data() == nullptr);

    // Move assignment
    DynamicArray<int> move_assigned_arr;
    move_assigned_arr = std::move(copy_arr);
    assert(move_assigned_arr.size() == 10);
    assert(move_assigned_arr[0] == 999);
    assert(copy_arr.empty());
    assert(copy_arr.data() == nullptr);

    // Non-trivial type test (std::string)
    DynamicArray<std::string> words;
    words.push_back("modern");
    words.push_back("cpp");
    words.push_back("raii");
    assert(words.size() == 3);
    assert(words.at(2) == "raii");

    // Bounds checking
    bool threw = false;
    try {
        (void)words.at(5);
    } catch (const std::out_of_range&) {
        threw = true;
    }
    assert(threw);

    std::cout << "All DynamicArray Rule-of-5 tests passed cleanly!\n";
    return 0;
}
