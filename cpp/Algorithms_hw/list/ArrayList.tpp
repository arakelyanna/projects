#pragma once
#include <stdexcept>
#include <cassert>
#include "List.h"


template<typename T>
ArrayList<T>::ArrayList(size_t capacity) {
	arr = new T[capacity];
	if (!arr) throw std::bad_alloc();
	m_capacity = capacity;
	m_size = 0;

}

template<typename T>
ArrayList<T>::ArrayList(const ArrayList& other) noexcept : m_size(other.m_size), m_capacity(other.m_capacity) {
	arr = new T[other.m_capacity];
	for (size_t i = 0; i < other.m_size; ++i)
		arr[i] = other.arr[i];
	
}


template<typename T>
ArrayList<T>::ArrayList( ArrayList&& other) noexcept{
	arr = other.arr; other.arr = nullptr;
	m_size = other.m_size; other.m_size = 0;
	m_capacity = other.m_capacity; other.m_capacity = 0;
	
}


template<typename T>
ArrayList<T>& ArrayList<T>::operator=(const ArrayList& other) noexcept{
	if (this != &other){
		m_size = other.m_size;
		m_capacity = other.m_capacity;
		arr = new T[other.m_capacity];
		for (size_t i = 0; i < other.m_size; ++i)
			arr[i] = other.arr[i];
	}
}


template<typename T>
ArrayList<T>& ArrayList<T>::operator=(ArrayList&& other) noexcept{
	if (this != &other){
		arr = other.arr; other.arr = nullptr;
		m_size = other.m_size; other.m_size = 0;
		m_capacity = other.m_capacity; other.m_capacity = 0;
	}
}


template<typename T>
void ArrayList<T>::insert(const T& val, size_t pos) {
	assert(m_size <= m_capacity);
	if (pos > m_size) {
		throw std::runtime_error("are you feeling bad or smth?");
	}
	if (m_size == m_capacity)
	{
		resize(2 * m_capacity);
	}
	if (pos == 0) push_front(val);
	if (pos == m_size) push_back(val);
	else{
		for (size_t i = m_size; i > pos; --i)
		{
			arr[i] = arr[i - 1];
		}
		arr[pos] = val;
		m_size++;
	}
}


template<typename T>
void ArrayList<T>::resize(size_t capacity) {
	T* temp = new T[capacity];
	if (!temp) throw std::bad_alloc();

	for (size_t i = 0; i < m_capacity; i++)
	{
		temp[i] = arr[i];
	}
	m_capacity = capacity;
	delete[] arr;
	arr = temp;
}

template<typename T>
bool ArrayList<T>::empty() const noexcept {
	return m_size == 0;
}

template<typename T>
const T& ArrayList<T>::getValue(size_t pos)  const {
	if (pos > m_size) throw std::runtime_error("Iii");
	return arr[pos];
}

template<typename T>
size_t ArrayList<T>::find(const T& val) const {
	for (size_t i = 0; i < m_size; i++)
	{
		if (arr[i] == val) return i;
	}
	return m_size;
}

template<typename T>
void ArrayList<T>::erase(size_t pos) {
	if (pos > m_size) throw std::runtime_error("wrong index");
	if (pos == 0) pop_front();
	if (pos == m_size) pop_back();
	for (size_t i = pos +1; i < m_size-1; i++)
	{
		arr[i-1] = arr[i];
	}
	--m_size;
}


template<typename T>
void ArrayList<T>::clear() {
	m_size = 0;
}

template<typename T>
size_t ArrayList<T>::size() const noexcept {
	return m_size;
}


template<typename T>
void ArrayList<T>::push_front(const T& val) {
	assert(m_size <= m_capacity);
	if (m_size == m_capacity)
	{
		resize(2 * m_capacity);
	}
	for (size_t i = m_size; i > 0; --i)
	{
		arr[i] = arr[i - 1];
	}
	arr[0] = val;
	m_size++;
}

template<typename T>
void ArrayList<T>::push_back(const T& val) {
	assert(m_size <= m_capacity);
	if (m_size == m_capacity)
	{
		resize(2 * m_capacity);
	}
	arr[m_size++] = val;
}


template<typename T>
void ArrayList<T>::pop_back(){
	if (empty()) return;
	--m_size;
}

template<typename T>
void ArrayList<T>::pop_front(){
	if (empty()) return;
	for (size_t i = 0; i < m_size -1 ; i++)
	{
		arr[i] = arr[i+1];
	}
	--m_size;
}


template<typename T>
const T& ArrayList<T>::operator[](size_t i) const {
	if (i > m_size) throw std::out_of_range("Index out of range");
	return arr[i];
}

