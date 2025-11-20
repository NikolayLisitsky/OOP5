#include "include/dynamic_array.h"
#include "include/my_memory_resource.h"
#include <iostream>

struct ComplexType {
    int x, y;
    std::string name;

    ComplexType(int x, int y, const std::string& name) : x(x), y(y), name(name) {}
};

int main() {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<int> alloc(&mem_res);

    lab5::DynamicArray<int> arr(alloc);

    arr.push_back(10);
    arr.push_back(20);
    arr.push_back(30);

    std::cout << "DynamicArray<int> contents:\n";
    for (auto it = arr.begin(); it != arr.end(); ++it) {
        std::cout << *it << ' ';
    }
    std::cout << '\n';

    lab5::DynamicArray<ComplexType> carr(alloc);
    carr.push_back(ComplexType(1, 2, "First"));
    carr.push_back(ComplexType(3, 4, "Second"));

    std::cout << "\nDynamicArray<ComplexType> contents:\n";
    for (const auto& item : carr) {
        std::cout << item.name << ": (" << item.x << ", " << item.y << ")\n";
    }

    return 0;
}