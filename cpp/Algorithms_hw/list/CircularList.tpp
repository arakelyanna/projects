#pragma once
#include "List.h"

template <typename T>
CircularList<T>::CircularList(const CircularList& other){
    clear();
    m_size = other.m_size;
    Node*current = other.head;
    for (size_t i = 0; i < other.m_size; i++)    
    {
        push_back(current->val);
        current = current->next;
    }
    push_back(current->val);
    
}

template <typename T>
CircularList<T>::CircularList(CircularList&& other) noexcept{
    clear();
    m_size = other.m_size;
    Node*current = other.head;
    for (size_t i = 0; i < other.m_size; i++)    
    {
        push_back(std::move(current->val));
        current = current->next;
    }
    push_back(current->val);
    
    
}

template <typename T>
CircularList<T>& CircularList<T>::operator=(const CircularList& other){
    if (this != &other)
    {
        clear();

        m_size = other.m_size;
        Node*current = new Node(other.head);
        for (size_t i = 0; i < other.m_size; i++)    
        {
            push_back(current->val);
            current = current->next;
        }
        push_back(current->val);
        
    }
    return *this;
}


template <typename T>
CircularList<T>& CircularList<T>::operator=(CircularList&& other) noexcept{
    if (this != &other)
    {
        clear();

        head=other.head; other.head=nullptr;
        m_size = other.m_size; other.m_size = 0;
    }
    return *this;
}

template <typename T>
void CircularList<T>::push_front(const T& val) {
    if (empty()) {
        Node* nv = new Node(val);
        nv->next = nv;
        nv->prev = nv;
        head = nv;
    } else {
        Node* nv = new Node(val, head, head->prev);
        head->prev->next = nv;
        head->prev = nv;
        head = nv;
    }
    ++m_size;
}

template <typename T>
void CircularList<T>::push_back(const T& val){
    if (empty())
    {
        Node* nv = new Node(val);
        nv->next = nv;
        nv->prev = nv;
        head = nv;
    }
    else{
        Node* nv = new Node(val, head, head->prev);
        head->prev->next = nv;
        head->prev = nv;
    }
    ++m_size;
}

template <typename T>
void CircularList<T>::insert(const T& val, size_t index){
    if (index > m_size) throw std::out_of_range("Out of range index");
    if (index == 0){
        push_front(val);
        return;
    }
    if (index == m_size){
        push_back(val);
        return;
    }else {
        Node* current = head;
        
        for (size_t i = 0; i < index-1; i++)
        
        {
            current= current->next;
        }
        
    
        Node* nv = new Node(val, current->next, current);
        nv->next->prev = nv;
        current->next= nv;
        ++m_size;
    }    

}

template <typename T>
void CircularList<T>::pop_front(){
    if (empty()) return;
    if (m_size == 1)
    {
        delete head;
        head = nullptr;
        --m_size;
        return;

    }

    Node* tmp = head;
    head = head->next;
    head->prev = tmp->prev;
    tmp->prev->prev = head;
    delete tmp;
    --m_size;
}

template <typename T>
void CircularList<T>::pop_back(){
    if (empty()) return;
    if (m_size == 1)
    {
        delete head;
        head = nullptr;
        --m_size;
        return;

    }
    
    Node* tmp = head->prev;
    tmp->next = head;
    head->prev = tmp->prev;
    delete tmp;

    --m_size;
}

template <typename T>
void CircularList<T>::erase(size_t index){
    if (index == 0) pop_front();
    if (index == m_size - 1) pop_back();
    if (index >= m_size)
    {
        throw std::out_of_range("Out of range index");
    }
    
    Node* current = head;
    for (size_t i = 0; i < index-1; ++i)
        current=current->next;

    current->next = current->next->next;
    delete current->next->prev;
    current->next->prev = current;

    --m_size;
}

template <typename T>
bool CircularList<T>::empty() const noexcept {
    return m_size==0;
}

template <typename T>
void CircularList<T>::clear(){
    while (!empty())
    {
        pop_back();
    }
}

template <typename T>
size_t CircularList<T>::size() const noexcept{
    return m_size;
}

template <typename T>
const T& CircularList<T>::operator[](size_t index) const{
    if (index >= m_size)
    {
        throw std::out_of_range("Out of range index");
    }
    
    Node* current = head; size_t i = 0;
    while (current->next!=head && i != index)
    {
        current=current->next; ++i;
    }
    return current->val;
    
}

template <typename T>
CircularList<T>::~CircularList(){
    clear();
}