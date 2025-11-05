#pragma once
#include "Adapter.h"

template<typename T>
void List<T>::push_back(const T&) {
	std::cout << "push back list\n";
}


template<typename T>
void List<T>::pop_back() {
	std::cout << "pop back list\n";
}

template<typename T>
void List<T>::push_front(const T&) {
	std::cout << "push front list\n";
}

template<typename T>
void List<T>::pop_front() {
	std::cout << "pop front list\n";
}

template<typename T>
std::size_t List<T>::size() const {
	std::cout << "size list\n";
	return m_size;

}

template<typename T>
const T& List<T>::front() {
	std::cout << "front list\n";
	return head->val;
}

template<typename T>
void List<T>::clear() {
	std::cout << "clear list\n";
}

template<typename T>
bool List<T>::empty() const {
	std::cout << "empty list\n";
	return true;

}



template<typename T>
void Stack<T>::push(const T&) {
	std::cout << "front list\n";
}

template<typename T>
void Stack<T>::pop() {
	std::cout << "pop stack\n";
}

template<typename T>
std::size_t Stack<T>::size() const {
	std::cout << "size stack\n";
	return m_size;

}

template<typename T>
const T& Stack<T>::top() const {
	std::cout << "top stack\n";
	return head->val;
}

template<typename T>
void Stack<T>::clear() {
	std::cout << "clear stack\n";
}

template<typename T>
bool Stack<T>::empty() const {
	std::cout << "empty stack\n";
	return true;
}

