#include "Deque.h"


template <size_t n, typename T>
ArrayDeque<n, T>::ArrayDeque(const ArrayDeque& other) {
    for (size_t i = 0; i < n; i++)
    {
        deque[i] = other.deque[i];
    }
    
    m_size = other.m_size;
    m_rear = other.m_rear;
    m_front = other.m_front;
}
template <size_t n, typename T>
ArrayDeque<n, T>::ArrayDeque(ArrayDeque&& other) noexcept {
    deque = std::move(other.deque);
    m_size = other.m_size;
    m_rear = other.m_rear;
    m_front = other.m_front;
}
template <size_t n, typename T>
ArrayDeque<n, T>& ArrayDeque<n, T>::operator=(const ArrayDeque<n, T>& other) {
    if (this != &other) {    
        for (size_t i = 0; i < n; i++)
        {
            deque[i] = other.deque[i];
        }
        
        m_size = other.m_size;
        m_rear = other.m_rear;
        m_front = other.m_front;
    }
    return *this;
}
template <size_t n, typename T>
ArrayDeque<n, T>& ArrayDeque<n, T>::operator=(ArrayDeque<n, T>&& other) noexcept {
    if (this != &other){
        deque = std::move(other.deque);
        m_size = other.m_size;
        m_rear = other.m_rear;
        m_front = other.m_front;
        return *this;
    }
}

template <size_t n, typename T>
void ArrayDeque<n, T>::push_front(const T& val) {
    if (m_size >= n) throw std::runtime_error("Deque is full");
    m_front = (m_front == 0) ? n : m_front - 1;
    deque[m_front] = val;
    ++m_size;
}

template <size_t n, typename T>
void ArrayDeque<n, T>::push_back(T&& val)  {
    if (m_size >= n) throw std::runtime_error("Deque is full");
    m_front = (m_front == 0) ? n : m_front - 1;
    deque[m_front] = std::move(val);
    ++m_size;
}

template <size_t n, typename T>
void ArrayDeque<n, T>::push_front(const T& val)  {
    if (m_size>=n) throw std::runtime_error("Deque is full");
    if(--m_front == 0) m_front=n;
    deque[m_front] = val;
    ++m_size;
    
}

template <size_t n, typename T>
void ArrayDeque<n, T>::push_front(T&& val) {
    if (m_size >= n) throw std::runtime_error("Deque is full");
    m_front = (m_front == 0) ? n : m_front - 1;
    deque[m_front] = std::move(val);
    ++m_size;
}

template <size_t n, typename T>
void ArrayDeque<n, T>::pop_back()  {
    if (empty()) throw std::runtime_error("Deque is empty");
    --m_rear;
    --m_size;
}

template <size_t n, typename T>
void ArrayDeque<n, T>::pop_front() {
    if (empty()) throw std::runtime_error("Deque is empty");
    m_front = (m_front + 1) % n;
    --m_size;
}
template <size_t n, typename T>
void ArrayDeque<n, T>::clear()  {
    m_front = m_rear = m_size = 0;
}

template <size_t n, typename T>
const T& ArrayDeque<n, T>::front() const  {
    return deque[m_front];
}

template <size_t n, typename T>
const T& ArrayDeque<n, T>::back() const  {
    return deque[m_rear-1];
}

template <size_t n, typename T>
std::size_t ArrayDeque<n, T>::size() const  {
    return m_size;
}

template <size_t n, typename T>
bool ArrayDeque<n, T>::empty() const noexcept  {
    return m_size==0;
}

