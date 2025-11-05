#pragma once
#include "List.h"

template <typename T>
CyclicList<T>::CyclicList(const CyclicList& other){
    clear();
    m_size = other.m_size;
    Node*current = other.head;
    while (current!=other.tail)
    {
        push_back(current->val);
        current = current->next;
    }
    push_back(current->val);
}

template <typename T>
CyclicList<T>::CyclicList(CyclicList&& other) noexcept{
    clear();
    m_size = other.m_size;
    Node*current = other.head;
    while (current!=other.tail)
    {
        push_back(std::move(current->val));
        current = current->next;
    }
    push_back(current->val);
    
}

template <typename T>
CyclicList<T>& CyclicList<T>::operator=(const CyclicList& other){
    if (this != &other)
    {
        clear();

        m_size = other.m_size;
        Node*current = new Node(other.head);
        while (current!=other.tail)
        {
            push_back(current->val);
            current = current->next;
        }
        push_back(current->val);
        
    }
    return *this;
}


template <typename T>
CyclicList<T>& CyclicList<T>::operator=(CyclicList&& other) noexcept{
    if (this != &other)
    {
        clear();

        head=other.head; other.head=nullptr;
        tail=other.tail; other.tail=nullptr;
        m_size = other.m_size; other.m_size = 0;
    }
    return *this;
}


template <typename T>
void CyclicList<T>::insert(const T& val, size_t index){
    if (index > m_size)
        throw std::out_of_range("Out of range index");\
    
    if (index == 0) push_front(val);
    else if (index == m_size) push_back(val);
    else{
        Node* current = head;
        for (size_t i = 0; i < index -1; i++)
        {
            current = current->next;
        }

        Node* nw = new Node(val, current->next);
        current->next=nw;
        ++m_size;
        
    }
}


template <typename T>
void CyclicList<T>::erase(size_t index){
    if (index >= m_size) throw std::out_of_range("Out of range index");
    if(index==0) pop_front();
    else if(index==m_size - 1) pop_back();
    else {
        Node* current = head;
        for (size_t i = 0; i < index-1; ++i)
            current=current->next;

        Node* tmp = current->next->next;
        delete current->next;
        current->next= tmp;
        --m_size;
    }
}

template <typename T>
void CyclicList<T>::push_front(const T& val){
    if (empty())
    {
        Node* nw = new Node(val);
        head = tail = nw;
        nw->next=head;
    }
    else {
        Node* nw = new Node(val, head);
        head = nw;
        tail->next=head;
    }
    
    ++m_size;
}

template <typename T>
void CyclicList<T>::push_back(const T& val){
    if (empty())
    {
        Node* nw = new Node(val);
        head = tail = nw;
        nw->next=head;
    }
    else {
        Node* nw = new Node(val, head);
        tail->next=nw;
        tail = nw;
    }
    
    ++m_size;
}

template <typename T>
void CyclicList<T>::pop_back(){
    if (empty()) return;
    
    if (m_size==1)
    {
        delete head;
        head = nullptr;
        tail = nullptr;
        
    }
    else{
        Node* current = head;
        for (size_t i = 0; i < m_size - 2; i++)
        {
            current=current->next;
        }
        current->next= head;
        delete tail;
        tail = current;
        
    }
    m_size--;
}

template <typename T>
void CyclicList<T>::pop_front(){
    if (empty()) return;
    
    if (m_size==1)
    {
        delete head;
        head = nullptr;
        tail = nullptr;
    }
    else{
        tail->next = head->next;
        delete head;
        head = tail->next;
    }
    m_size--;
}

template <typename T>
bool CyclicList<T>::empty() const noexcept {
    return m_size==0;
}

template <typename T>
void CyclicList<T>::clear(){
    while (!empty())
    {
        pop_front();
    }
}

template <typename T>
size_t CyclicList<T>::size() const noexcept{
    return m_size;
}

template <typename T>
const T& CyclicList<T>::operator[](size_t index) const{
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

// template<typename T>
// void concat(const CircularList<T>& lst){
//     if(lst.empty()) return false;

//     auto fast = 
// }

template <typename T>
CyclicList<T>::~CyclicList(){
    clear();
}