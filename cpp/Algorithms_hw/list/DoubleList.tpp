#pragma once
#include "List.h"

template<typename T>
DoubleList<T>::DoubleList(const DoubleList& other) noexcept{

	clear();
	head = other.head;
	tail = other.tail;
	Node* current=head;
	for (size_t i = 0; i < other.m_size; i++)
	{
		push_back(current->val);
		current=current->next;
	}
	
	
}
template<typename T>
DoubleList<T>::DoubleList(DoubleList&& other) noexcept {
	clear();
	m_size = other.m_size;
	head = other.head;
	tail = other.tail;
	other.head = nullptr;
	other.tail = nullptr;
	other.m_size = 0;
}
template<typename T>
DoubleList<T>& DoubleList<T>::operator=(const DoubleList& other) noexcept{
	if (this != &other)
	{
		clear();
		head = other.head;
		tail = other.head;
		Node* current=head;
		for (size_t i = 0; i < other.m_size; i++)
		{
			push_back(current->val);
			current=current->next;
		}
		
	}
	return *this;
}
template<typename T>
DoubleList<T>& DoubleList<T>::operator=(DoubleList&& other) noexcept{
	clear();
	head = other.head; other.head = nullptr;
	tail = other.tail; other.tail = nullptr;
	m_size = other.m_size; other.m_size = 0;
	return *this;
}



template<typename T>
void DoubleList<T>::insert(const T& val, size_t pos) {
	if (pos > m_size)
	{
		throw std::runtime_error("Are you feeling bad??");
	}
	if (pos == 0) push_front(val);
	if (pos == m_size) push_back(val);
	else
	{
		Node* current = head;
		
		for (size_t i = 0;i < pos - 1; ++i)
			current = current->next;

		Node* nw = new Node(val, current->next, current);
		current->next->prev = nw;
		current->next = nw;
		++m_size;

	}
}

template<typename T>
void DoubleList<T>::push_front(const T& val) {
	if (!head) {
		assert(!tail);
		head = tail = new Node(val, nullptr, head);
	}
	else {
		head->prev = new Node(val, head, nullptr);
		head = head->prev;
	}
	++m_size;
}

template<typename T>
void DoubleList<T>::push_back(const T& val) {
	if (!head) {
		assert(!tail);
		head = tail = new Node(val, nullptr, nullptr);
	}
	else {
		tail->next = new Node(val, nullptr, tail);
		tail = tail->next;
	}
	++m_size;
}


template<typename T>
bool DoubleList<T>::empty() const noexcept {
	return m_size == 0;
}


template<typename T>
void DoubleList<T>::erase(size_t pos){
	if (pos > m_size)
	{
		throw std::runtime_error("Are you feeling bad??");
	}
	if (pos == 0) pop_front();
	if (pos == m_size) pop_back();
	else{
		Node* current = head;
		size_t i=0;
		while (i < pos-1)
		{
			current=current->next;
			i++;
		}
		current->next= current->next->next;
		delete current->next->prev;
		current->next->prev = current;
		--m_size;
	}
}
template<typename T>
void DoubleList<T>::pop_back(){
	if (!head) {
		assert(!tail);
		return;
	}
	if(m_size == 1){
		delete head;
		head = tail = nullptr;
	}
	else {
		tail = tail->prev;
		delete tail->next;
		tail->next = nullptr;
	}
	--m_size;
}

template<typename T>
void DoubleList<T>::pop_front(){
	if (!head) {
		assert(!tail);
		return;
	}
	else {
		head = head->next;
		delete head->prev;
		head->prev = nullptr;
	}
	--m_size;
}



template<typename T>
void DoubleList<T>::clear(){
	while (m_size)
	{
		pop_back();
	}
}

template<typename T>
size_t DoubleList<T>::find(const T& val) const{

	for (size_t i = 0; i < m_size; i++)
	{
		if (this->operator[](i) == val)
			return i;
	}
	
	return m_size;
}

template<typename T>
const T& DoubleList<T>::getValue(size_t pos) const{
	return this->operator[](pos);
}

template<typename T>
size_t DoubleList<T>::size() const noexcept{
	return m_size;
}

template<typename T>
const T& DoubleList<T>::operator[](size_t i) const{
	if(empty()) throw std::runtime_error("Index out of range");
	if (i >= m_size) throw std::out_of_range("Index out of range");
	
	Node* current = head;
	for (size_t j = 0; j < i; j++)
		current = current->next;
	return current->val;
}

template<typename T>
DoubleList<T>::~DoubleList(){
	clear();
}