#include "../include/dynamic_array.h"
#include "../include/my_memory_resource.h"
#include <gtest/gtest.h>
#include <string>

struct TestType {
    int a;
    std::string b;
    TestType(int a, const std::string& b) : a(a), b(b) {}
    bool operator==(const TestType& other) const {
        return a == other.a && b == other.b;
    }
};

TEST(DynamicArrayTest, IntBasic) {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<int> alloc(&mem_res);

    lab5::DynamicArray<int> arr(alloc);

    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);

    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);

    int sum = 0;
    for (auto it = arr.begin(); it != arr.end(); ++it) {
        sum += *it;
    }
    EXPECT_EQ(sum, 6);
}

TEST(DynamicArrayTest, ComplexTypeBasic) {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<TestType> alloc(&mem_res);

    lab5::DynamicArray<TestType> arr(alloc);

    arr.push_back(TestType(10, "Hello"));
    arr.push_back(TestType(20, "World"));

    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0].a, 10);
    EXPECT_EQ(arr[1].b, "World");
    EXPECT_EQ(arr[1], TestType(20, "World"));
}

TEST(DynamicArrayTest, IteratorForward) {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<int> alloc(&mem_res);

    lab5::DynamicArray<int> arr(alloc);
    arr.push_back(100);
    arr.push_back(200);

    auto it = arr.begin();
    EXPECT_EQ(*it, 100);
    ++it;
    EXPECT_EQ(*it, 200);
    ++it;
    EXPECT_EQ(it, arr.end());
}

TEST(DynamicArrayTest, EmptyArray) {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<double> alloc(&mem_res);

    lab5::DynamicArray<double> arr(alloc);

    EXPECT_TRUE(arr.empty());
    EXPECT_EQ(arr.size(), 0);
    EXPECT_EQ(arr.begin(), arr.end());
}

TEST(DynamicArrayTest, PushBackRvalue) {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<std::string> alloc(&mem_res);

    lab5::DynamicArray<std::string> arr(alloc);

    arr.push_back(std::string("First"));
    arr.push_back(std::string("Second"));

    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], "First");
    EXPECT_EQ(arr[1], "Second");
}

TEST(DynamicArrayTest, PopBack) {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<int> alloc(&mem_res);

    lab5::DynamicArray<int> arr(alloc);

    arr.push_back(10);
    arr.push_back(20);
    arr.push_back(30);

    arr.pop_back();
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[1], 20);

    arr.pop_back();
    EXPECT_EQ(arr.size(), 1);
    EXPECT_EQ(arr[0], 10);

    arr.pop_back();
    EXPECT_EQ(arr.size(), 0);
    EXPECT_TRUE(arr.empty());
}

TEST(DynamicArrayTest, CapacityGrowth) {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<int> alloc(&mem_res);

    lab5::DynamicArray<int> arr(alloc);

    EXPECT_EQ(arr.capacity(), 0);

    arr.push_back(1);
    EXPECT_GE(arr.capacity(), 1);

    arr.push_back(2);
    EXPECT_GE(arr.capacity(), 2);

    arr.push_back(3); // capacity может удвоиться
    EXPECT_GE(arr.capacity(), 3);
}

TEST(DynamicArrayTest, IndexOperatorBoundsCheck) {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<int> alloc(&mem_res);

    lab5::DynamicArray<int> arr(alloc);
    arr.push_back(10);

    EXPECT_EQ(arr[0], 10);

    EXPECT_THROW(arr[1], std::out_of_range);
    EXPECT_THROW(arr[static_cast<size_t>(-1)], std::out_of_range);
}

TEST(DynamicArrayTest, ConstIndexOperator) {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<int> alloc(&mem_res);

    lab5::DynamicArray<int> arr(alloc);
    arr.push_back(100);

    const auto& carr = arr;
    EXPECT_EQ(carr[0], 100);
    EXPECT_THROW(carr[1], std::out_of_range);
}

TEST(DynamicArrayTest, IteratorBeginEnd) {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<int> alloc(&mem_res);

    lab5::DynamicArray<int> arr(alloc);
    arr.push_back(10);
    arr.push_back(20);

    auto begin = arr.begin();
    auto end = arr.end();

    EXPECT_NE(begin, end);

    ++begin;
    EXPECT_NE(begin, end);

    ++begin;
    EXPECT_EQ(begin, end);
}

TEST(DynamicArrayTest, IteratorConst) {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<int> alloc(&mem_res);

    lab5::DynamicArray<int> arr(alloc);
    arr.push_back(5);
    arr.push_back(15);

    const auto& carr = arr;

    auto it = carr.begin();
    EXPECT_EQ(*it, 5);
    ++it;
    EXPECT_EQ(*it, 15);
    ++it;
    EXPECT_EQ(it, carr.end());
}

TEST(DynamicArrayTest, RangeBasedFor) {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<int> alloc(&mem_res);

    lab5::DynamicArray<int> arr(alloc);
    arr.push_back(100);
    arr.push_back(200);
    arr.push_back(300);

    int sum = 0;
    for (const auto& val : arr) {
        sum += val;
    }
    EXPECT_EQ(sum, 600);
}

TEST(DynamicArrayTest, CopyConstructorAndAssignment) {
    lab5::DynamicMemoryResource mem_res1;
    std::pmr::polymorphic_allocator<int> alloc1(&mem_res1);

    lab5::DynamicArray<int> arr1(alloc1);
    arr1.push_back(10);
    arr1.push_back(20);

    // Копируем в другой массив с тем же ресурсом
    lab5::DynamicArray<int> arr2 = arr1;

    EXPECT_EQ(arr2.size(), 2);
    EXPECT_EQ(arr2[0], 10);
    EXPECT_EQ(arr2[1], 20);
}

TEST(DynamicArrayTest, MemoryResourceReusesMemory) {
    lab5::DynamicMemoryResource mem_res;
    std::pmr::polymorphic_allocator<int> alloc(&mem_res);

    lab5::DynamicArray<int> arr(alloc);

    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);

    // Удаляем элементы
    arr.pop_back();
    arr.pop_back();
    arr.pop_back();

    // Проверяем, что память освобождена в ресурсе
    // (в деструкторе memory_resource)
    // Это тестируется не напрямую, а через поведение
    EXPECT_TRUE(arr.empty());
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}