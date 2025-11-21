#ifndef MYSTACK_H
#define MYSTACK_H
#include <memory_resource>
#include <iterator>
#include <cstddef>
#include <stdexcept>
#include <concepts>
#include <type_traits>

template <typename T, typename allocator_type>
    requires std::is_default_constructible_v<T> && 
             std::is_same_v<allocator_type, std::pmr::polymorphic_allocator<T>>
class MyStack {
private:
    struct Node {
        T data;
        Node* next;
        
        template<typename... Args>
        requires std::constructible_from<T, Args...>
        Node(Node* n = nullptr, Args&&... args) 
            : data(std::forward<Args>(args)...), next(n) {}
    };
    
    Node* top_node = nullptr;
    size_t stack_size = 0;
    std::pmr::polymorphic_allocator<Node> allocator;
public:        
    using value_type = T;
    using size_type = size_t;

    class Iterator {
    private:
        Node* current;
        
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        
        explicit Iterator(Node* node = nullptr) : current(node) {}
        
        reference operator*() const { return current->data; }
        pointer operator->() const { return &current->data; }
        
        Iterator& operator++() {
            current = current->next;
            return *this;
        }
        
        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }
        
        bool operator==(const Iterator& other) const { return current == other.current; }
        bool operator!=(const Iterator& other) const { return current != other.current; }
    };
    
    explicit MyStack(std::pmr::memory_resource* mr = std::pmr::get_default_resource()) 
        : allocator(mr) {}
    
    ~MyStack() {
        clear();
    }
    
    template<typename... Args>
    requires std::constructible_from<T, Args...>
    void emplace(Args&&... args) {
        Node* new_node = allocator.allocate(1);
        try {
            std::construct_at(new_node, top_node, std::forward<Args>(args)...);
            top_node = new_node;
            ++stack_size;
        } catch (...) {
            allocator.deallocate(new_node, 1);
            throw;
        }
    }
    
    void push(const T& value) {
        emplace(value);
    }
    
    void push(T&& value) {
        emplace(std::move(value));
    }
    
    void pop() {
        if (empty()) {
            throw std::runtime_error("pop from empty stack");
        }
        
        Node* temp = top_node;
        top_node = top_node->next;
        std::destroy_at(temp);
        allocator.deallocate(temp, 1);
        --stack_size;
    }
    
    T& top() {
        if (empty()) {
            throw std::runtime_error("top from empty stack");
        }
        return top_node->data;
    }
    
    const T& top() const {
        if (empty()) {
            throw std::runtime_error("top from empty stack");
        }
        return top_node->data;
    }
    
    bool empty() const { return top_node == nullptr; }
    size_t size() const { return stack_size; }
    
    void clear() noexcept {
        while (!empty()) {
            Node* temp = top_node;
            top_node = top_node->next;
            std::destroy_at(temp);
            allocator.deallocate(temp, 1);
        }
        stack_size = 0;
    }
        
    Iterator begin() { return Iterator(top_node); }
    Iterator end() { return Iterator(nullptr); }
    
    class ConstIterator {
    private:
        const Node* current;
        
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = const T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;
        
        explicit ConstIterator(const Node* node = nullptr) : current(node) {}
        
        reference operator*() const { return current->data; }
        pointer operator->() const { return &current->data; }
        
        ConstIterator& operator++() {
            current = current->next;
            return *this;
        }
        
        ConstIterator operator++(int) {
            ConstIterator temp = *this;
            ++(*this);
            return temp;
        }
        
        bool operator==(const ConstIterator& other) const { return current == other.current; }
        bool operator!=(const ConstIterator& other) const { return current != other.current; }
    };
    
    ConstIterator begin() const { return ConstIterator(top_node); }
    ConstIterator end() const { return ConstIterator(nullptr); }
    ConstIterator cbegin() const { return ConstIterator(top_node); }
    ConstIterator cend() const { return ConstIterator(nullptr); }
};

#endif