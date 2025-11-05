#pragma once
#include <list>

template<typename T>
class Queue {
public:
    Queue(){}
    
    void push(const T&);
    void pop();
    const T& front() const;
    const T& back() const;
    bool empty const(); 

private:
    std::list<T> queue;
};

#include "Queue.tpp"