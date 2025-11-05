#include "Deque.h"



template<typename T>
LinkedDeque<T>::LinkedDeque(const LinkedDeque<T>& other) noexcept 
	: head(nullptr), tail(nullptr), m_size(0) {
	Node* current = other.head;
	while (current) {
		push_back(current->value);
		current = current->next;
	}
}

template<typename T>
LinkedDeque<T>::LinkedDeque(LinkedDeque<T>&& other) noexcept 
	: head(other.head), tail(other.tail), m_size(other.m_size) {
	other.head = nullptr;
	other.tail = nullptr;
	other.m_size = 0;
}

template<typename T>
LinkedDeque<T>& LinkedDeque<T>::operator=(const LinkedDeque<T>& other) noexcept {
	if (this != &other) {
		clear();
		Node* current = other.head;
		while (current) {
			push_back(current->value);
			current = current->next;
		}
	}
	return *this;
}

template<typename T>
LinkedDeque<T>& LinkedDeque<T>::operator=(LinkedDeque<T>&& other) noexcept {
	if (this != &other) {
		clear();
		head = other.head;
		tail = other.tail;
		m_size = other.m_size;
		other.head = nullptr;
		other.tail = nullptr;
		other.m_size = 0;
	}
	return *this;
}

template<typename T>
void LinkedDeque<T>::push_back(const T& val) {
	if (empty()) {
		head = tail = new Node(val);
	} else {
		Node* temp = new Node(val);
		temp->prev = tail;
		tail->next = temp;
		tail = temp;
	}
	++m_size;
}

template<typename T>
void LinkedDeque<T>::push_back(T&& val) {
	if (empty()) {
		head = tail = new Node(std::move(val));
	} else {
		Node* temp = new Node(std::move(val));
		temp->prev = tail;
		tail->next = temp;
		tail = temp;
	}
	++m_size;
}

template<typename T>
void LinkedDeque<T>::push_front(const T& val) {
	if (empty()) {
		head = tail = new Node(val);
	} else {
		Node* temp = new Node(val);
		temp->next = head;
		head->prev = temp;
		head = temp;
	}
	++m_size;
}

template<typename T>
void LinkedDeque<T>::push_front(T&& val) {
	if (empty()) {
		head = tail = new Node(std::move(val));
	} else {
		Node* temp = new Node(std::move(val));
		temp->next = head;
		head->prev = temp;
		head = temp;
	}
	++m_size;
}
template<typename T>
void LinkedDeque<T>::pop_back() {
	if (empty()) {
		return;
	}
	if (m_size == 1) {
		delete tail;
		head = tail = nullptr;
	} else {
		Node* temp = tail->prev;
		delete tail;
		temp->next = nullptr;
		tail = temp;
	}
	--m_size;
}

template<typename T>
void LinkedDeque<T>::pop_front() {
	if (empty()) {
		return;
	}
	if (m_size == 1) {
		delete head;
		head = tail = nullptr;
	} else {
		Node* temp = head->next;
		delete head;
		temp->prev = nullptr;
		head = temp;
	}
	--m_size;
}

template<typename T>
void LinkedDeque<T>::clear() {
	while (!empty()) {
		pop_back();
	}
}

template<typename T>
const T& LinkedDeque<T>::front() const {
	if (!head) {
		throw std::runtime_error("Deque is empty");
	}
	return head->value;
}

template<typename T>
const T& LinkedDeque<T>::back() const {
	if (!tail) {
		throw std::runtime_error("Deque is empty");
	}
	return tail->value;
}

template<typename T>
std::size_t LinkedDeque<T>::size() const {
	return m_size;
}

template<typename T>
bool LinkedDeque<T>::empty() const noexcept {
	return m_size == 0;
}


template<typename T>
LinkedDeque<T>::~LinkedDeque() {
	clear();
}