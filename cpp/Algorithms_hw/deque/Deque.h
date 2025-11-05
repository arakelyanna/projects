#pragma once
#include <iostream>
#include <array>

template<typename T>
class Deque
{
public:
	virtual void push_back(const T&) = 0;
	virtual void push_back(T&&) = 0;
	virtual void push_front(const T&) = 0;
	virtual void push_front(T&&) = 0;
	virtual void pop_back() = 0;
	virtual void pop_front() = 0;
	virtual void clear() = 0;
	virtual const T& front() const = 0;
	virtual const T& back() const = 0;
	virtual std::size_t size() const = 0;
	virtual bool empty() const noexcept = 0;
	
	virtual void swap(size_t, size_t);

	virtual ~Deque(){}

};


template<typename T>
class LinkedDeque : public Deque<T>
{
public:
	LinkedDeque() : head(nullptr), tail(nullptr), m_size(0){}
	LinkedDeque(const LinkedDeque<T>& other) noexcept;
	LinkedDeque(LinkedDeque<T>&& other) noexcept;
	LinkedDeque<T>& operator=(const LinkedDeque<T>& other) noexcept;
	LinkedDeque<T>& operator=(LinkedDeque<T>&& other) noexcept;

	void push_back(const T& val) override;
	void push_back(T&& val) override;
	void push_front(const T& val) override;
	void push_front(T&& val) override;
	void pop_back() override;
	void pop_front() override;
	void clear() override;
	const T& front() const override;
	const T& back() const override;
	std::size_t size() const override;
	bool empty() const noexcept override;

	void swap(size_t index1, size_t index2);
	~LinkedDeque(){
		clear();
	}

private:
	struct Node {
		Node(const T& val, Node* next = nullptr, Node* prev = nullptr) noexcept : next(next), prev(prev), value(val) {}
		Node(T&& val, Node* next = nullptr, Node* prev = nullptr) noexcept : next(next), prev(prev), value(std::move(val)) {}

		T value;
		Node* next;
		Node* prev;
	};

	Node* head;
	Node* tail;
	std::size_t m_size;
};

template <size_t n, typename T>
class ArrayDeque : public Deque<T>
{
public:
	ArrayDeque(): m_front(0), m_rear(0), m_size(0) {
	}
	ArrayDeque(const ArrayDeque& other);
	ArrayDeque(ArrayDeque&& other) noexcept;
	ArrayDeque<n, T>& operator=(const ArrayDeque& other);
	ArrayDeque<n, T>& operator=(ArrayDeque&& other) noexcept;

	void push_back(const T&) override;
	void push_back(T&&) override;
	void push_front(const T&) override;
	void push_front(T&&) override;
	void pop_back() override;
	void pop_front() override;
	void clear() override;
	const T& front() const override;
	const T& back() const override;
	std::size_t size() const override;
	bool empty() const noexcept override;

	void swap(size_t index1, size_t index2) override;

private:
	std::array<T, n> deque;
	size_t m_front;
	size_t m_rear;
	size_t m_size;
};

#include "LinkedDeque.tpp"
#include "ArrayDeque.tpp"