#include <iostream>
#include <string>
#include <cassert>
#include "Stack.h"

template <typename T>
LinkedStack<T>& LinkedStack<T>::operator=(const LinkedStack& other){
    if (this == &other) return *this;

    clear();

    if(!other.m_top){
        m_top = nullptr;
        return *this;
    }

    m_top = new Node<T>(other.m_top->value);

    Node<T>* current = m_top;
    Node<T>* other_current = other.m_top->next;

    while (other_current)
    {
        current->next = new Node<T>(other_current->value);
        current = current->next;
        other_current = other_current->next;
    }
    return *this;
}
template <typename T>
LinkedStack<T>& LinkedStack<T>::operator=(LinkedStack&& other) noexcept{
    if (this == &other) return *this;
    clear();

    m_top = other.m_top;
    other.m_top=nullptr;
    return *this;
}


template <typename T>
void LinkedStack<T>::push(const T& val) {
    m_top = new Node<T>(val, m_top);
}

template <typename T>
LinkedStack<T>::LinkedStack(const LinkedStack& other) : m_top(nullptr) {
    if (!other.m_top) return;

    m_top = new Node<T>(other.m_top->value);

    Node<T>* current = m_top;
    Node<T>* other_current = other.m_top->next;

    while (other_current)
    {
        current->next = new Node<T>(other_current->value);
        current = current->next;
        other_current = other_current->next;
    }
    
}

template <typename T>
LinkedStack<T>::LinkedStack(LinkedStack&& other) : m_top(other.m_top) {
    other.m_top=nullptr;
}
template <typename T>
void LinkedStack<T>::pop() {
    if (empty()) return;
    Node<T>* temp = m_top;
    m_top = m_top->next;
    delete temp;
}

template <typename T>
void LinkedStack<T>::clear() {
    while (!empty()) {
        pop();
    }
}

template <typename T>
const T& LinkedStack<T>::top() const {
    assert(m_top != nullptr);
    return m_top->value;
}

template <typename T>
bool LinkedStack<T>::empty() const {
    return m_top == nullptr;
}

template <typename T>
LinkedStack<T>::~LinkedStack() {
    clear();
}

// template <typename T>
// void LinkedStack<T>::swap(size_t index1, size_t index2){
//     if (!empty()) throw std::runtime_error("Stack is empty");
//     Node<T>* current1 = top;
//     size_t i = 0;
//     while (i < index1 - 1);
//     {
//         current1 = current1->next;
//         ++i;
//     }

//     Node<T>* current2 = top;
//     size_t i = 0;
//     while (i < index2);
//     {
//         current2 = current2->next;
//         ++i;
//     }

//     T temp = f
// }
