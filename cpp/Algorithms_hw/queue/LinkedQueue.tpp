#include "Queue.h"
#include <initializer_list>
#include <iostream>

template <typename T>
LinkedQueue<T>::LinkedQueue(const LinkedQueue<T>& other)noexcept {
	if(!empty()) clear();

	Node* current = new Node;
	current = other.head;
	while (current)
	{
		enqueue(current->value);
		current = current->next;
	}
	
}

template <typename T>
LinkedQueue<T>::LinkedQueue(LinkedQueue<T>&& other) noexcept{
	if(!empty()) clear();

	head = new Node; head = other.head;
	tail = new Node; tail = other.tail;
	other.head = nullptr;
	other.tail = nullptr;
}

template <typename T>
LinkedQueue<T>::LinkedQueue(std::initializer_list<T> l) noexcept : head(nullptr), tail(nullptr)  {
	for (auto i : l) {
		enqueue(i);
	}
}

template <typename T>
LinkedQueue<T>& LinkedQueue<T>::operator=(const LinkedQueue<T>& other) noexcept {
	if(!empty()) clear();
	else if(this == other) return *this;
	Node* current = other.head;
	while (current)
	{
		enqueue(current->value);
		current = current->next;
	}
    return *this;
	
}

template <typename T>
LinkedQueue<T>& LinkedQueue<T>::operator=(LinkedQueue<T>&& other) noexcept{
	if(!empty()) clear();
	else if(this == other) return *this;
	head = new Node; 
    head = other.head;
	tail = new Node; 
    tail = other.tail;
	other.head = nullptr;
	other.tail = nullptr;
	
    return *this;
}

template <typename T>
void LinkedQueue<T>::enqueue(const T& val) {
	Node* node = new Node;
	node->value = val;
	node->next = nullptr;
	if (empty())
	{
		head = node;
		tail = node;
	}
	else {
		tail->next = node;
		tail = node;
	}
}

template <typename T>
void LinkedQueue<T>::dequeue() {
	if (!empty()) {
		Node* tmp = head->next;
		delete head;
		head = tmp;
		if (!head) {
			tail = nullptr;
		}
	}
	else {
		throw std::runtime_error("Queue is empty");
	}
}

template <typename T>
bool LinkedQueue<T>::empty() const {
	return head == nullptr;
}

template <typename T>
void LinkedQueue<T>::clear(){
	while (!empty())
	{
		dequeue();
	}
	
}
template <typename T>
const T& LinkedQueue<T>::front() const{
	if (!empty())
	{
		return head->value;
	}
	else
	{
		throw std::runtime_error("Queue is empty");
	}
}

template <typename T>
const T& LinkedQueue<T>::rear() const {
	if (!empty())
	{
		return tail->value;
	}
	else
	{
		throw std::runtime_error("Queue is empty");
	}
}