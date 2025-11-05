#include <iostream>
#include <string>
#include <cassert>
#include "Stack.h"



template <std::size_t n, typename T>
ArrayStack<n, T>::ArrayStack(const ArrayStack<n, T>& other){
    for (std::size_t i = 0; i < n; i++)
    {
        stack[i] = other.stack[i];
    }
    m_top = other.m_top;
    other.m_top = 0;
}

template <std::size_t n, typename T>
ArrayStack<n, T>::ArrayStack(ArrayStack<n, T>&& other) noexcept{
    if(!(&other==this)) {
        for (std::size_t i = 0; i < n; i++)
        {
            stack[i] = std::move(other.stack[i]);
        }
        m_top = other.m_top;
        other.m_top = 0;
    }
    return;
}

template <std::size_t n, typename T>
ArrayStack<n ,T>& ArrayStack<n, T>::operator=(const ArrayStack<n, T>& other){
    for (std::size_t i = 0; i < n; i++)
    {
        stack[i] = other.stack[i];
    }
    m_top = other.m_top;
}

template <std::size_t n, typename T>
ArrayStack<n ,T>& ArrayStack<n, T>::operator=(ArrayStack<n, T>&& other) noexcept {
    if(!(&other==this)) {
        for (std::size_t i = 0; i < n; i++)
        {
            stack[i] = std::move(other.stack[i]);
        }
        m_top = other.m_top;
        other.m_top = 0;
    }
    return *this;
}

template <std::size_t n, typename T>
void ArrayStack<n, T>::push(const T& value){
    if (m_top < n)
    {
        stack[m_top++] = value;
    }
    else
        throw std::out_of_range("stack overflow");
}

template <std::size_t n, typename T>
void ArrayStack<n, T>::pop(){
    if (m_top == 0)
    {
        throw std::runtime_error("stack is empty");
    }
    m_top--;
}

template <std::size_t n, typename T>
void ArrayStack<n, T>::clear(){
    m_top = 0;
}

template <std::size_t n, typename T>
const T& ArrayStack<n, T>::top() const{
    if (m_top!=0)
    {
        return stack[m_top - 1];
    }
    else
        throw std::runtime_error("stack is empty");
}

template <std::size_t n, typename T>
bool ArrayStack<n, T>::empty() const {
    return m_top==0;
}

// template <std::size_t n, typename T>
// void ArrayStack<n, T>::swap(size_t index1, size_t index2){
//     assert(index1>=0 && index1 <n && index2>=0 && index2 < n);
//     T temp = stack[index1];
//     stack[index1] = stack[index2];
//     stack[index2] = temp;
// }
