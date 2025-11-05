#include "Queue.h"
#include <array>
#include <initializer_list>
#include <iostream>


template <std::size_t n, typename T>
CyclicQueue<n, T>::CyclicQueue(const CyclicQueue<n, T>& other)noexcept {
	front_m = other.front_m;
	size_m = other.size_m;
	rear_m = other.rear_m;
	for (std::size_t i = 0; i < size_m+1; i++)
	{
		queue[i] = other.queue[i];
	}
}


template <std::size_t n, typename T>
CyclicQueue<n, T>::CyclicQueue(CyclicQueue<n, T>&& other) noexcept{
	size_m = other.size_m;
	front_m = other.front_m;
	rear_m = other.rear_m;
	other.front_m = 0;
	other.size_m = 0;
	other.rear_m = 0;
	queue = std::move(other.queue);
}

template <std::size_t n, typename T>
CyclicQueue<n, T>::CyclicQueue(std::initializer_list<T> l) noexcept : size_m(0), front_m(0), rear_m(0)  {
	for (auto i : l) {
		enqueue(i);
	}
}

template <std::size_t n, typename T>
CyclicQueue<n, T>& CyclicQueue<n, T>::operator=(const CyclicQueue<n, T>& other) noexcept {
	front_m = other.front_m;
	size_m = other.size_m;
	rear_m = other.rear_m;
	for (std::size_t i = 0; i < size_m + 1; i++)
	{
		queue[i] = other.queue[i];
	}

    return *this;

}

template <std::size_t n, typename T>
CyclicQueue<n, T>& CyclicQueue<n, T>::operator=(CyclicQueue<n, T>&& other) noexcept{
	size_m = other.size_m;
	front_m = other.front_m;
	rear_m = other.rear_m;
	other.front_m = 0;
	other.size_m = 0;
	other.rear_m = 0;
	queue = std::move(other.queue);

    return *this;
}

template <std::size_t n, typename T>
void CyclicQueue<n, T>::enqueue(const T& val) {
	if (size_m<n)
	{
		rear = rear%(n+1);
		queue[rear_m++] = val;
		++size_m;
	}
	else
	{
		throw std::out_of_range("Queue is full");
	}
}

template <std::size_t n, typename T>
void CyclicQueue<n, T>::dequeue() {
	if (!empty())
	{
		front_m = ++front_m % (n + 1);
		size_m--;
	}
	else
		throw std::out_of_range("Queue is empty");
}

template <std::size_t n, typename T>
std::size_t CyclicQueue<n, T>::size() const {
	return size_m;
}


template <std::size_t n, typename T>
bool CyclicQueue<n, T>::empty() const{
	return size_m == 0;
}

template <std::size_t n, typename T>
const T& CyclicQueue<n, T>::front() const {
	return queue[front_m];
}

template <std::size_t n, typename T>
const T& CyclicQueue<n, T>::rear() const {
	return queue[rear_m-1];
}