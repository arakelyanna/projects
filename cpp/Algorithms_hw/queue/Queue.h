#pragma once
#include <array>
#include <initializer_list>

template <typename T>
class Queue {
public:
	virtual void enqueue(const T&) = 0;
	virtual void dequeue() = 0;
	virtual std::size_t size() const = 0;
	virtual bool empty() const = 0;
	virtual const T& front() const = 0;
	void clear()=0;
	virtual const T& rear() const = 0;
	virtual void swap(size_t, size_t);

	virtual ~Queue() = default;
};


template <std::size_t n, typename T>
class CyclicQueue : public Queue<T> {
public:
	CyclicQueue<n, T>() : front_m(0), rear_m(0), size_m(0) {
		queue = { 0 };
	}
	CyclicQueue<n, T>(const CyclicQueue& other)noexcept;
	CyclicQueue<n, T>(CyclicQueue&& other) noexcept;
	CyclicQueue<n, T>(std::initializer_list<T> l) noexcept;

	CyclicQueue& operator=(const CyclicQueue& other)noexcept;
	CyclicQueue& operator=(CyclicQueue&& other) noexcept;
	void enqueue(const T& val);
	void dequeue();
	std::size_t size() const;
	bool empty() const;
	void clear();
	const T& front() const;
	const T& rear() const;
	void swap(size_t index1, size_t index2);
	
	private:
	std::array<T, n + 1> queue;
	std::size_t size_m, front_m, rear_m;
};


template<typename T>
class LinkedQueue {
	public:
	LinkedQueue() :head(nullptr), tail(nullptr) {}
	LinkedQueue<T>(const LinkedQueue& other)noexcept;
	LinkedQueue<T>(LinkedQueue&& other) noexcept;

	LinkedQueue<T>(std::initializer_list<T> l) noexcept ;
	
	LinkedQueue& operator=(const LinkedQueue& other) noexcept;
	LinkedQueue& operator=(LinkedQueue&& other) noexcept;
	void enqueue(const T& val);
	
	void dequeue();
	bool empty() const;
	void clear();
	const T& front() const;
	const T& rear() const;
	void swap(size_t index1, size_t index2);

private:
	struct Node {
		T value;
		Node* next;
	};
	Node* head;
	Node* tail;
};


#include "CyclicQueue.tpp"
#include "LinkedQueue.tpp"