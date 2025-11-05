#pragma once
#include <iostream>

template <typename T>
class  IStack {
public:
	virtual void push(const T&) = 0;
	virtual void pop() = 0;
	virtual const T& top() const = 0;
	virtual std::size_t size() const = 0;
	virtual void clear() = 0;
	virtual bool empty() const = 0;

};


template <typename T>
class  Stack : public IStack<T> {
public:
	Stack() : head(nullptr), m_size(0) {}

	virtual void push(const T&);
	virtual void pop();
	virtual const T& top() const;
	virtual std::size_t size() const;
	virtual void clear();
	virtual bool empty() const;
private:
	struct Node {
		Node* next;
		T val;
	};

	Node* head;
	std::size_t m_size;
};

template <typename T>
class IList {
public:
	virtual void push_back(const T&) = 0;
	virtual void pop_back() = 0;
	virtual void push_front(const T&) = 0;
	virtual void pop_front() = 0;
	virtual std::size_t size() const = 0;
	virtual const T& front() = 0;
	virtual void clear() = 0;
	virtual bool empty() const = 0;
};



template<typename T>
class List : public IList<T> {
public:
	List() : head(nullptr), tail(nullptr), m_size(0){}
	void push_back(const T&);
	void pop_back();
	void push_front(const T&);
	void pop_front();
	std::size_t size() const;
	const T& front();
	void clear();
	bool empty() const;

private:
	struct Node {
		Node* next;
		T val;
	};
	Node* head;
	Node* tail;
	std::size_t m_size;
};

template<typename T>
class Adapter : public Stack<T> {
private:
	List<T> list;

public:
	void push(const T& val) {
		std::cout << "Adapted list push_back function\n";
		list.push_back(val);
	}

};

#include "Adapter_impl.tpp"
