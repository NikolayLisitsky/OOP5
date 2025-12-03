#include "include/dynamic_array.h"
#include "include/my_memory_resource.h"
#include <iostream>
#include <string>
#include <limits>

struct ComplexType {
    int x, y;
    std::string name;

    ComplexType(int x = 0, int y = 0, const std::string& name = "")
        : x(x), y(y), name(name) {}
    
    friend std::ostream& operator<<(std::ostream& os, const ComplexType& obj) {
        return os << obj.name << ": (" << obj.x << ", " << obj.y << ")";
    }
    
    friend std::istream& operator>>(std::istream& is, ComplexType& obj) {
        std::cout << "Enter name: ";
        is >> obj.name;
        std::cout << "Enter x: ";
        is >> obj.x;
        std::cout << "Enter y: ";
        is >> obj.y;
        return is;
    }
};

template<typename T>
void displayMenu() {
    std::cout << "\n=== DynamicArray Menu ===\n";
    std::cout << "1. Add element (push_back)\n";
    std::cout << "2. Remove last element (pop_back)\n";
    std::cout << "3. Access element by index\n";
    std::cout << "4. Display all elements\n";
    std::cout << "5. Display size and capacity\n";
    std::cout << "6. Check if empty\n";
    std::cout << "7. Clear console\n";
    std::cout << "8. Switch to Int array\n";
    std::cout << "9. Switch to ComplexType array\n";
    std::cout << "0. Exit\n";
    std::cout << "Choice: ";
}

template<typename T>
void handleIntArray(lab5::DynamicArray<T>& arr) {
    int choice;
    
    while (true) {
        displayMenu<T>();
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input!\n";
            continue;
        }
        
        switch (choice) {
            case 0:
                return;
                
            case 1: {
                T value;
                std::cout << "Enter integer value: ";
                std::cin >> value;
                if (std::cin.fail()) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid input!\n";
                } else {
                    arr.push_back(value);
                    std::cout << "Added: " << value << "\n";
                }
                break;
            }
                
            case 2:
                if (!arr.empty()) {
                    std::cout << "Removed last element\n";
                    arr.pop_back();
                } else {
                    std::cout << "Array is empty!\n";
                }
                break;
                
            case 3: {
                std::size_t index;
                std::cout << "Enter index: ";
                std::cin >> index;
                if (std::cin.fail() || index >= arr.size()) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid index!\n";
                } else {
                    std::cout << "Element at index " << index << ": " << arr[index] << "\n";
                }
                break;
            }
                
            case 4:
                std::cout << "\nArray contents (" << arr.size() << " elements):\n";
                if (arr.empty()) {
                    std::cout << "[empty]\n";
                } else {
                    std::cout << "Using iterator:\n";
                    for (auto it = arr.begin(); it != arr.end(); ++it) {
                        std::cout << *it << " ";
                    }
                    std::cout << "\n\nUsing range-based for:\n";
                    for (const auto& elem : arr) {
                        std::cout << elem << " ";
                    }
                    std::cout << "\n";
                }
                break;
                
            case 5:
                std::cout << "Size: " << arr.size() << "\n";
                std::cout << "Capacity: " << arr.capacity() << "\n";
                break;
                
            case 6:
                std::cout << "Array is " << (arr.empty() ? "empty" : "not empty") << "\n";
                break;
                
            case 7:
                system("clear");
                break;
                
            case 8:
                return;
                
            case 9:
                std::cout << "Switching to ComplexType array...\n";
                return;
                
            default:
                std::cout << "Invalid choice!\n";
        }
        
        // Clear input buffer
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

template<>
void handleIntArray<ComplexType>(lab5::DynamicArray<ComplexType>& arr) {
    int choice;
    
    while (true) {
        displayMenu<ComplexType>();
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input!\n";
            continue;
        }
        
        switch (choice) {
            case 0:
                return;
                
            case 1: {
                ComplexType value;
                std::cin >> value;
                if (std::cin.fail()) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid input!\n";
                } else {
                    arr.push_back(value);
                    std::cout << "Added: " << value << "\n";
                }
                break;
            }
                
            case 2:
                if (!arr.empty()) {
                    std::cout << "Removed last element\n";
                    arr.pop_back();
                } else {
                    std::cout << "Array is empty!\n";
                }
                break;
                
            case 3: {
                std::size_t index;
                std::cout << "Enter index: ";
                std::cin >> index;
                if (std::cin.fail() || index >= arr.size()) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid index!\n";
                } else {
                    std::cout << "Element at index " << index << ": " << arr[index] << "\n";
                }
                break;
            }
                
            case 4:
                std::cout << "\nArray contents (" << arr.size() << " elements):\n";
                if (arr.empty()) {
                    std::cout << "[empty]\n";
                } else {
                    std::cout << "Using iterator:\n";
                    for (auto it = arr.begin(); it != arr.end(); ++it) {
                        std::cout << *it << "\n";
                    }
                    std::cout << "\nUsing range-based for:\n";
                    for (const auto& elem : arr) {
                        std::cout << elem << "\n";
                    }
                }
                break;
                
            case 5:
                std::cout << "Size: " << arr.size() << "\n";
                std::cout << "Capacity: " << arr.capacity() << "\n";
                break;
                
            case 6:
                std::cout << "Array is " << (arr.empty() ? "empty" : "not empty") << "\n";
                break;
                
            case 7:
                system("clear");
                break;
                
            case 8:
                std::cout << "Switching to Int array...\n";
                return;
                
            case 9:
                return;
                
            default:
                std::cout << "Invalid choice!\n";
        }
        
        // Clear input buffer
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main() {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<int> alloc(&mem_res);
    
    lab5::DynamicArray<int> intArray(alloc);
    lab5::DynamicArray<ComplexType> complexArray(alloc);
    
    int mainChoice;
    
    // Добавим несколько примеров для демонстрации
    intArray.push_back(10);
    intArray.push_back(20);
    intArray.push_back(30);
    
    complexArray.push_back(ComplexType(1, 2, "First"));
    complexArray.push_back(ComplexType(3, 4, "Second"));
    
    std::cout << "=== DynamicArray Interactive Demo ===\n";
    std::cout << "Created with custom memory resource\n";
    std::cout << "Pre-loaded examples:\n";
    std::cout << "- Int array: 3 elements\n";
    std::cout << "- ComplexType array: 2 elements\n\n";
    
    bool usingIntArray = true;
    
    while (true) {
        std::cout << "\n=== MAIN MENU ===\n";
        std::cout << "Currently using: " << (usingIntArray ? "Int array" : "ComplexType array") << "\n";
        std::cout << "1. Work with Int array\n";
        std::cout << "2. Work with ComplexType array\n";
        std::cout << "3. Memory resource info\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";
        
        std::cin >> mainChoice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input!\n";
            continue;
        }
        
        switch (mainChoice) {
            case 0:
                std::cout << "Goodbye!\n";
                return 0;
                
            case 1:
                usingIntArray = true;
                handleIntArray(intArray);
                break;
                
            case 2:
                usingIntArray = false;
                handleIntArray(complexArray);
                break;
                
            case 3:
                std::cout << "\n=== Memory Resource Info ===\n";
                std::cout << "Custom DynamicMemoryResource is active\n";
                std::cout << "All allocations are tracked\n";
                std::cout << "Memory will be freed automatically on exit\n";
                break;
            default:
                std::cout << "Invalid choice!\n";
        }
        
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    return 0;
}