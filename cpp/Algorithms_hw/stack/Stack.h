#pragma once
#include <array>


template <typename T>
struct Node {
    Node() : next(nullptr){}
    Node(const T& v, Node<T>* n = nullptr) : value(v), next(n) {}
    T value;
    Node* next;
};

template <typename T>
class Stack {
public:
    virtual void push(const T&) = 0;
    virtual void pop() = 0;
    virtual void clear() = 0;
    virtual const T& top() const = 0;
    virtual bool empty() const = 0;
	// virtual void swap(size_t, size_t) = 0;

    virtual ~Stack() {}
    
};


template <typename T>
class LinkedStack : public Stack<T> {
public:
    LinkedStack() : m_top(nullptr) {}
    void push(const T&) override;
    LinkedStack(const LinkedStack& );
    LinkedStack(LinkedStack&& );
    LinkedStack& operator=(const LinkedStack&);
    LinkedStack& operator=(LinkedStack&&) noexcept;
    void pop() override;
    void clear() override;
    const T& top() const override;
    bool empty() const override ;

	// void swap(size_t index1, size_t index2);

    ~LinkedStack();
private:
    Node<T>* m_top;
    T& operator[](size_t i) const;
};

template<std::size_t n, typename T> 
class ArrayStack : public Stack<T> {
    public:
    ArrayStack() : m_top(0){};
    ArrayStack(const ArrayStack&);
    ArrayStack(ArrayStack&&) noexcept;
    ArrayStack& operator=(const ArrayStack&);
    ArrayStack& operator=(ArrayStack&&) noexcept;
    void push(const T&);
    void pop();
    void clear();
    const T& top() const;
    bool empty() const;
	// void swap(size_t index1, size_t index2);
    ~ArrayStack() = default;
private:

    std::size_t m_top = 0;
    T stack[n];
};

#include "LinkedStack.tpp"
#include "ArrayStack.tpp"