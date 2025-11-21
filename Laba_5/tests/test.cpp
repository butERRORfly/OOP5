#include <gtest/gtest.h>
#include "../include/MyAllocator.h"
#include "../include/MyStack.h"
#include <vector>
#include <memory>
#include <string>
#include <cmath>

class MyAllocatorTest : public ::testing::Test {
protected:
    void SetUp() override {
        allocator = std::make_unique<MyAllocator>();
    }

    void TearDown() override {
        allocator.reset();
    }

    std::unique_ptr<MyAllocator> allocator;
};

// Базовые тесты аллокатора
TEST_F(MyAllocatorTest, BasicAllocationDeallocation) {
    void* ptr = allocator->allocate(100);
    EXPECT_NE(ptr, nullptr);
    EXPECT_NO_THROW(allocator->deallocate(ptr, 100));
}

TEST_F(MyAllocatorTest, MultipleAllocations) {
    void* ptr1 = allocator->allocate(50);
    void* ptr2 = allocator->allocate(100);
    void* ptr3 = allocator->allocate(200);
    
    EXPECT_NE(ptr1, nullptr);
    EXPECT_NE(ptr2, nullptr);
    EXPECT_NE(ptr3, nullptr);
    
    EXPECT_NE(ptr1, ptr2);
    EXPECT_NE(ptr2, ptr3);
    
    EXPECT_NO_THROW(allocator->deallocate(ptr1, 50));
    EXPECT_NO_THROW(allocator->deallocate(ptr2, 100));
    EXPECT_NO_THROW(allocator->deallocate(ptr3, 200));
}

TEST_F(MyAllocatorTest, ReuseMemory) {
    void* ptr1 = allocator->allocate(100);
    allocator->deallocate(ptr1, 100);
    
    void* ptr2 = allocator->allocate(100);
    // Память должна быть переиспользована
    EXPECT_EQ(ptr1, ptr2);
    EXPECT_NO_THROW(allocator->deallocate(ptr2, 100));
}

TEST_F(MyAllocatorTest, DifferentSizes) {
    void* small_ptr = allocator->allocate(1);
    void* medium_ptr = allocator->allocate(1024);
    void* large_ptr = allocator->allocate(4096);
    
    EXPECT_NE(small_ptr, nullptr);
    EXPECT_NE(medium_ptr, nullptr);
    EXPECT_NE(large_ptr, nullptr);
    
    EXPECT_NO_THROW(allocator->deallocate(small_ptr, 1));
    EXPECT_NO_THROW(allocator->deallocate(medium_ptr, 1024));
    EXPECT_NO_THROW(allocator->deallocate(large_ptr, 4096));
}

// Кастомные структуры для тестирования
struct Person {
    std::string name;
    int age;
    double salary;
    
    Person() : name(""), age(0), salary(0.0) {}
    Person(const std::string& n, int a, double s) : name(n), age(a), salary(s) {}
    
    bool operator==(const Person& other) const {
        return name == other.name && age == other.age && salary == other.salary;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const Person& p) {
        os << "Person{name: " << p.name << ", age: " << p.age << ", salary: " << p.salary << "}";
        return os;
    }
};

struct Point3D {
    double x, y, z;
    
    Point3D() : x(0), y(0), z(0) {}
    Point3D(double x_val, double y_val, double z_val) : x(x_val), y(y_val), z(z_val) {}
    
    double length() const { return std::sqrt(x*x + y*y + z*z); }
    
    bool operator==(const Point3D& other) const {
        return x == other.x && y == other.y && z == other.z;
    }
};

struct Employee {
    int id;
    std::string department;
    std::vector<std::string> skills;
    
    Employee() : id(0), department("") {}
    Employee(int emp_id, const std::string& dept, const std::vector<std::string>& sk) 
        : id(emp_id), department(dept), skills(sk) {}
    
    bool operator==(const Employee& other) const {
        return id == other.id && department == other.department && skills == other.skills;
    }
};

struct ComplexData {
    std::string tag;
    std::vector<int> values;
    std::unique_ptr<double> computed_value;
    
    ComplexData() : tag(""), computed_value(nullptr) {}
    ComplexData(const std::string& t, const std::vector<int>& v, double comp_val = 0.0) 
        : tag(t), values(v), computed_value(std::make_unique<double>(comp_val)) {}
    
    // Правило пяти - нужны из-за unique_ptr
    ComplexData(const ComplexData& other) 
        : tag(other.tag), values(other.values), 
          computed_value(other.computed_value ? std::make_unique<double>(*other.computed_value) : nullptr) {}
    
    ComplexData(ComplexData&& other) noexcept = default;
    
    ComplexData& operator=(const ComplexData& other) {
        if (this != &other) {
            tag = other.tag;
            values = other.values;
            computed_value = other.computed_value ? std::make_unique<double>(*other.computed_value) : nullptr;
        }
        return *this;
    }
    
    ComplexData& operator=(ComplexData&& other) noexcept = default;
    
    bool operator==(const ComplexData& other) const {
        bool comp_equal = (!computed_value && !other.computed_value) || 
                         (computed_value && other.computed_value && *computed_value == *other.computed_value);
        return tag == other.tag && values == other.values && comp_equal;
    }
};

// Тесты контейнера с аллокатором
class MyStackWithAllocatorTest : public ::testing::Test {
protected:
    void SetUp() override {
        allocator = std::make_unique<MyAllocator>();
    }

    void TearDown() override {
        allocator.reset();
    }

    std::unique_ptr<MyAllocator> allocator;
};

TEST_F(MyStackWithAllocatorTest, PushPopWithAllocator) {
    MyStack<int, std::pmr::polymorphic_allocator<int>> stack(allocator.get());
    
    stack.push(1);
    stack.push(2);
    stack.push(3);
    
    EXPECT_EQ(stack.size(), 3);
    EXPECT_EQ(stack.top(), 3);
    
    stack.pop();
    EXPECT_EQ(stack.top(), 2);
    EXPECT_EQ(stack.size(), 2);
    
    stack.pop();
    EXPECT_EQ(stack.top(), 1);
    EXPECT_EQ(stack.size(), 1);
    
    stack.pop();
    EXPECT_TRUE(stack.empty());
}

TEST_F(MyStackWithAllocatorTest, EmplaceWithAllocator) {
    MyStack<std::string, std::pmr::polymorphic_allocator<std::string>> stack(allocator.get());
    
    stack.emplace("Hello");
    stack.emplace("World");
    stack.emplace(5, 'X'); // Создает строку "XXXXX"
    
    EXPECT_EQ(stack.size(), 3);
    EXPECT_EQ(stack.top(), "XXXXX");
    
    stack.pop();
    EXPECT_EQ(stack.top(), "World");
    
    stack.pop();
    EXPECT_EQ(stack.top(), "Hello");
}

// Тесты с кастомными структурами

TEST_F(MyStackWithAllocatorTest, PersonStructWithAllocator) {
    MyStack<Person, std::pmr::polymorphic_allocator<Person>> stack(allocator.get());
    
    // Push объектов Person
    stack.push(Person("Alice", 30, 50000.0));
    stack.emplace("Bob", 25, 45000.0); // emplace с параметрами конструктора
    stack.push(Person("Charlie", 35, 60000.0));
    
    EXPECT_EQ(stack.size(), 3);
    EXPECT_EQ(stack.top().name, "Charlie");
    EXPECT_EQ(stack.top().age, 35);
    EXPECT_EQ(stack.top().salary, 60000.0);
    
    stack.pop();
    EXPECT_EQ(stack.top().name, "Bob");
    EXPECT_EQ(stack.top().age, 25);
    
    stack.pop();
    EXPECT_EQ(stack.top().name, "Alice");
    
    stack.pop();
    EXPECT_TRUE(stack.empty());
}

TEST_F(MyStackWithAllocatorTest, Point3DStructWithAllocator) {
    MyStack<Point3D, std::pmr::polymorphic_allocator<Point3D>> stack(allocator.get());
    
    stack.emplace(1.0, 2.0, 3.0);
    stack.emplace(4.0, 5.0, 6.0);
    stack.emplace(7.0, 8.0, 9.0);
    
    EXPECT_EQ(stack.size(), 3);
    EXPECT_DOUBLE_EQ(stack.top().x, 7.0);
    EXPECT_DOUBLE_EQ(stack.top().y, 8.0);
    EXPECT_DOUBLE_EQ(stack.top().z, 9.0);
    EXPECT_DOUBLE_EQ(stack.top().length(), std::sqrt(7*7 + 8*8 + 9*9));
    
    stack.pop();
    EXPECT_DOUBLE_EQ(stack.top().x, 4.0);
    
    stack.clear();
    EXPECT_TRUE(stack.empty());
}

TEST_F(MyStackWithAllocatorTest, EmployeeStructWithAllocator) {
    MyStack<Employee, std::pmr::polymorphic_allocator<Employee>> stack(allocator.get());
    
    std::vector<std::string> backend_skills = {"C++", "Python", "Database"};
    std::vector<std::string> frontend_skills = {"JavaScript", "React", "CSS"};
    std::vector<std::string> devops_skills = {"Docker", "Kubernetes", "AWS"};
    
    stack.emplace(1, "Backend", backend_skills);
    stack.emplace(2, "Frontend", frontend_skills);
    stack.emplace(3, "DevOps", devops_skills);
    
    EXPECT_EQ(stack.size(), 3);
    EXPECT_EQ(stack.top().id, 3);
    EXPECT_EQ(stack.top().department, "DevOps");
    EXPECT_EQ(stack.top().skills.size(), 3);
    EXPECT_EQ(stack.top().skills[0], "Docker");
    
    stack.pop();
    EXPECT_EQ(stack.top().id, 2);
    EXPECT_EQ(stack.top().department, "Frontend");
    
    // Добавляем еще одного сотрудника через push
    Employee new_emp(4, "ML", {"Python", "TensorFlow"});
    stack.push(new_emp);
    EXPECT_EQ(stack.top().id, 4);
}

TEST_F(MyStackWithAllocatorTest, ComplexDataStructWithAllocator) {
    MyStack<ComplexData, std::pmr::polymorphic_allocator<ComplexData>> stack(allocator.get());
    
    std::vector<int> data1 = {1, 2, 3, 4, 5};
    std::vector<int> data2 = {10, 20, 30};
    std::vector<int> data3 = {100, 200};
    
    stack.emplace("dataset1", data1, 15.0);
    stack.emplace("dataset2", data2, 60.0);
    stack.push(ComplexData("dataset3", data3, 300.0));
    
    EXPECT_EQ(stack.size(), 3);
    EXPECT_EQ(stack.top().tag, "dataset3");
    EXPECT_EQ(stack.top().values.size(), 2);
    EXPECT_EQ(stack.top().values[0], 100);
    EXPECT_TRUE(stack.top().computed_value != nullptr);
    EXPECT_DOUBLE_EQ(*stack.top().computed_value, 300.0);
    
    stack.pop();
    EXPECT_EQ(stack.top().tag, "dataset2");
    EXPECT_DOUBLE_EQ(*stack.top().computed_value, 60.0);
}

TEST_F(MyStackWithAllocatorTest, MixedOperationsWithCustomStruct) {
    MyStack<Person, std::pmr::polymorphic_allocator<Person>> stack(allocator.get());
    
    // Чередуем push и emplace
    stack.push(Person("John", 40, 70000.0));
    stack.emplace("Mary", 28, 55000.0);
    stack.push(Person("David", 32, 48000.0));
    stack.emplace("Sarah", 45, 75000.0);
    
    EXPECT_EQ(stack.size(), 4);
    
    // Проверяем порядок
    EXPECT_EQ(stack.top().name, "Sarah");
    stack.pop();
    EXPECT_EQ(stack.top().name, "David");
    stack.pop();
    EXPECT_EQ(stack.top().name, "Mary");
    stack.pop();
    EXPECT_EQ(stack.top().name, "John");
    stack.pop();
    EXPECT_TRUE(stack.empty());
}

TEST_F(MyStackWithAllocatorTest, IteratorWithAllocator) {
    MyStack<int, std::pmr::polymorphic_allocator<int>> stack(allocator.get());
    std::vector<int> values = {1, 2, 3, 4, 5};
    
    for (int val : values) {
        stack.push(val);
    }
    
    // Проверка итераторов
    std::vector<int> result;
    for (auto it = stack.begin(); it != stack.end(); ++it) {
        result.push_back(*it);
    }
    
    // Элементы в стеке хранятся в обратном порядке
    std::vector<int> expected = {5, 4, 3, 2, 1};
    EXPECT_EQ(result, expected);
}

TEST_F(MyStackWithAllocatorTest, ConstIteratorWithAllocator) {
    MyStack<int, std::pmr::polymorphic_allocator<int>> stack(allocator.get());
    stack.push(10);
    stack.push(20);
    stack.push(30);
    
    const auto& const_stack = stack;
    
    std::vector<int> result;
    for (auto it = const_stack.cbegin(); it != const_stack.cend(); ++it) {
        result.push_back(*it);
    }
    
    std::vector<int> expected = {30, 20, 10};
    EXPECT_EQ(result, expected);
}

TEST_F(MyStackWithAllocatorTest, ClearWithAllocator) {
    MyStack<int, std::pmr::polymorphic_allocator<int>> stack(allocator.get());
    
    for (int i = 0; i < 10; ++i) {
        stack.push(i);
    }
    
    EXPECT_EQ(stack.size(), 10);
    EXPECT_FALSE(stack.empty());
    
    stack.clear();
    
    EXPECT_EQ(stack.size(), 0);
    EXPECT_TRUE(stack.empty());
}

TEST_F(MyStackWithAllocatorTest, ExceptionSafety) {
    MyStack<int, std::pmr::polymorphic_allocator<int>> stack(allocator.get());
    
    EXPECT_THROW(stack.pop(), std::runtime_error);
    EXPECT_THROW(stack.top(), std::runtime_error);
    
    // После исключения стек должен оставаться в валидном состоянии
    EXPECT_TRUE(stack.empty());
    
    stack.push(42);
    EXPECT_NO_THROW(stack.top());
    EXPECT_NO_THROW(stack.pop());
}

// Тест производительности/стресс-тест с кастомными структурами
TEST_F(MyStackWithAllocatorTest, StressTestWithCustomStruct) {
    MyStack<Person, std::pmr::polymorphic_allocator<Person>> stack(allocator.get());
    const int NUM_ELEMENTS = 500;
    
    for (int i = 0; i < NUM_ELEMENTS; ++i) {
        stack.emplace("Person" + std::to_string(i), 20 + (i % 50), 30000.0 + i * 100);
    }
    
    EXPECT_EQ(stack.size(), NUM_ELEMENTS);
    
    for (int i = NUM_ELEMENTS - 1; i >= 0; --i) {
        EXPECT_EQ(stack.top().name, "Person" + std::to_string(i));
        stack.pop();
    }
    
    EXPECT_TRUE(stack.empty());
}

// Тест на утечки памяти с кастомными структурами
TEST_F(MyAllocatorTest, MemoryLeakCheckWithCustomStruct) {
    {
        MyStack<Employee, std::pmr::polymorphic_allocator<Employee>> stack(allocator.get());
        std::vector<std::string> skills = {"C++", "Java", "Python"};
        
        for (int i = 0; i < 50; ++i) {
            stack.emplace(i, "Department" + std::to_string(i % 5), skills);
        }
        // Деструктор стека должен освободить всю память
    }
    
    // Аллокатор должен корректно очиститься в своем деструкторе
    EXPECT_NO_THROW(allocator.reset());
}

// Тест с разными типами в одном тестовом случае
TEST_F(MyStackWithAllocatorTest, MultipleCustomTypes) {
    // Тестируем разные структуры в одном тесте
    MyStack<Person, std::pmr::polymorphic_allocator<Person>> person_stack(allocator.get());
    MyStack<Point3D, std::pmr::polymorphic_allocator<Point3D>> point_stack(allocator.get());
    
    person_stack.emplace("Test", 100, 1000.0);
    point_stack.emplace(1.5, 2.5, 3.5);
    
    EXPECT_EQ(person_stack.top().name, "Test");
    EXPECT_DOUBLE_EQ(point_stack.top().x, 1.5);
    
    person_stack.clear();
    point_stack.clear();
    
    EXPECT_TRUE(person_stack.empty());
    EXPECT_TRUE(point_stack.empty());
}