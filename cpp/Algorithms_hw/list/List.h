#pragma once
#include <iostream>

template<typename T>
class List
{
public:
    virtual void push_front(const T&) = 0;
    virtual void push_back(const T&) = 0;
    virtual void insert(const T&, size_t) = 0;
    virtual void pop_front() = 0;
    virtual void pop_back() = 0;
    virtual void erase(size_t) = 0;
    virtual bool empty() const noexcept= 0;
    virtual void clear() = 0;
    virtual size_t size() const noexcept = 0;
    virtual const T& operator[](size_t) const = 0;
    virtual ~List() = default;

    
};



template<typename T>
class CyclicList : public List<T> {
public:
    CyclicList() : m_size(0), head(nullptr), tail(nullptr) {}
    CyclicList(const CyclicList&);
    CyclicList(CyclicList&&) noexcept;
    CyclicList& operator=(const CyclicList&);
    CyclicList& operator=(CyclicList&&) noexcept;
    void push_front(const T&);
    void push_back(const T&);
    void insert(const T&, size_t);
    void pop_front();
    void pop_back();
    void erase(size_t);
    bool empty() const noexcept;
    void clear();
    size_t size() const noexcept;
    const T& operator[](size_t) const;
    ~CyclicList();



    // void concat(const SingleList<T>& lst);
private:

    struct Node
    {
        Node(const T& val, Node* head = nullptr) : val(val), next(head){}
        Node(T&& val, Node* head = nullptr) : val(std::move(val)), next(head) {}
        Node(const Node& other) : val(other.val), next(other.next){}
        
        T val;
        Node* next;
    };
    size_t m_size;
    Node* head;
    Node* tail;
};



template <typename T>
class DoubleList : public List<T> {
public:
	DoubleList() : head(nullptr), tail(nullptr), m_size(0) {}
	DoubleList(const DoubleList&) noexcept;
	DoubleList(DoubleList&&) noexcept;
	DoubleList& operator=(const DoubleList&) noexcept;
	DoubleList& operator=(DoubleList&&) noexcept;
	void insert(const T& val, size_t pos);
	void push_back(const T& val);
	void push_front(const T& val);
	void pop_back();
	void pop_front();
	void erase(size_t pos);
	const T& getValue(size_t pos) const;
	size_t size() const noexcept;
	bool empty() const noexcept;
	size_t find(const T& val) const;
	void clear();
	const T& operator[](size_t i) const;
	~DoubleList();
private:
	struct Node
	{
		Node(const T& val, Node* next = nullptr, Node* prev = nullptr) : val(val), next(next), prev(prev){}
		T val;
		Node* next;
		Node* prev;
	};

	Node* head;
	Node* tail;
	size_t m_size;
};


template<typename T>
class CircularList : public List<T> {
public:
    CircularList() : m_size(0), head(nullptr){}
    CircularList(const CircularList&);
    CircularList(CircularList&&) noexcept;
    CircularList& operator=(const CircularList&);
    CircularList& operator=(CircularList&&) noexcept;
    void push_front(const T&);
    void push_back(const T&);
    void insert(const T&, size_t);
    void pop_front();
    void pop_back();
    void erase(size_t);
    bool empty() const noexcept;
    void clear();
    size_t size() const noexcept;
    const T& operator[](size_t) const;
    ~CircularList();
private:

    struct Node
    {
        Node(const T& val, Node* next = nullptr, Node* prev = nullptr) : val(val), next(next), prev(prev) {}
        Node(T&& val, Node* next = nullptr, Node* prev = nullptr) : val(std::move(val)), next(next), prev(prev) {}
        Node(const Node& other) : val(other.val), next(other.next), prev(other.prev){}
        T val;
        Node* next;
        Node* prev;
    };
    size_t m_size;
    Node* head;
};

template <typename T>
class ArrayList : public List<T> {
public:
	ArrayList(size_t capacity = 20);
	ArrayList(const ArrayList&) noexcept;
	ArrayList( ArrayList&&) noexcept;
	ArrayList& operator=(const ArrayList&) noexcept;
	ArrayList& operator=(ArrayList&&) noexcept;
	void insert(const T& val, size_t pos);
	void push_front(const T& val);
	void push_back(const T& val);
	void pop_front();
	void pop_back();
	void erase(size_t pos) ;
	const T& getValue(size_t pos) const;
	size_t size() const noexcept;
	bool empty() const noexcept;
	size_t find(const T& val) const;
	void clear();
    const T& operator[](size_t) const;
	~ArrayList() {
		delete[]arr;
	}
private:
	void resize(size_t);
private:
	T* arr;
	size_t m_size;
	size_t m_capacity;
	
};


#include "ArrayList.tpp"
#include "CyclicList.tpp"
#include "DoubleList.tpp"
#include "CircularList.tpp"