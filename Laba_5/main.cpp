#include <iostream>
#include <string>
#include "include/MyAllocator.h"
#include "include/MyStack.h"

struct Person {
    std::string name;
    int age;
    double salary;
    
    Person() : name(""), age(0), salary(0.0) {}
    Person(const std::string& n, int a, double s) : name(n), age(a), salary(s) {}
    
    friend std::ostream& operator<<(std::ostream& os, const Person& p) {
        os << "Person{name: " << p.name << ", age: " << p.age << ", salary: " << p.salary << "}";
        return os;
    }
};

int main() {
    std::cout << "=== Демонстрация с int ===" << std::endl;
    {
        MyAllocator allocator;
        MyStack<int, std::pmr::polymorphic_allocator<int>> intStack(&allocator);
        
        for (int i = 1; i <= 5; ++i) {
            intStack.push(i * 10);
        }
        
        std::cout << "Размер стека: " << intStack.size() << std::endl;
        std::cout << "Верхний элемент: " << intStack.top() << std::endl;
        
        std::cout << "Элементы стека (с начала до конца): ";
        for (auto it = intStack.begin(); it != intStack.end(); ++it) {
            std::cout << *it << " ";
        }
        std::cout << std::endl;
        
        while (!intStack.empty()) {
            std::cout << "Извлечен: " << intStack.top() << std::endl;
            intStack.pop();
        }
    }
    
    std::cout << "\n=== Демонстрация с Person ===" << std::endl;
    {
        MyAllocator allocator;
        MyStack<Person, std::pmr::polymorphic_allocator<Person>> personStack(&allocator);
        
        Person p1("Alice", 25, 50000.0);
        personStack.push(p1);
        
        personStack.push(Person("Bob", 30, 60000.0));
        
        personStack.emplace("Charlie", 35, 70000.0);
        personStack.emplace("Diana", 28, 55000.0);
        
        std::cout << "Размер стека: " << personStack.size() << std::endl;
        std::cout << "Верхний элемент: " << personStack.top() << std::endl;
        
        std::cout << "Все элементы стека:" << std::endl;
        for (auto it = personStack.cbegin(); it != personStack.cend(); ++it) {
            std::cout << "  " << *it << std::endl;
        }
        
        std::cout << "Извлечение элементов:" << std::endl;
        while (!personStack.empty()) {
            std::cout << "Извлечен: " << personStack.top() << std::endl;
            personStack.pop();
        }
    }
    
    std::cout << "\n=== Демонстрация с std::string ===" << std::endl;
    {
        MyAllocator allocator;
        MyStack<std::string, std::pmr::polymorphic_allocator<std::string>> stringStack(&allocator);
        
        stringStack.push("Hello");
        stringStack.push("World");
        stringStack.emplace("from");
        stringStack.emplace("MyStack");
        
        std::cout << "Содержимое стека строк:" << std::endl;
        for (const auto& str : stringStack) {  // Использование range-based for
            std::cout << str << " ";
        }
        std::cout << std::endl;
        
        stringStack.clear();
        std::cout << "После очистки размер: " << stringStack.size() << std::endl;
    }
    
    std::cout << "\n=== Демонстрация обработки ошибок ===" << std::endl;
    {
        MyAllocator allocator;
        MyStack<double, std::pmr::polymorphic_allocator<double>> doubleStack(&allocator);
        
        try {
            doubleStack.push(3.14);
            std::cout << "Добавлен элемент: " << doubleStack.top() << std::endl;
            doubleStack.pop();
            
            doubleStack.pop();
        } catch (const std::exception& e) {
            std::cout << "Поймано исключение: " << e.what() << std::endl;
        }
        
        try {
            std::cout << doubleStack.top() << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Поймано исключение: " << e.what() << std::endl;
        }
    }
    
    return 0;
}