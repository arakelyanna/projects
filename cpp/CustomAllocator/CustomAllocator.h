#ifndef CUSTOM_ALLOCATOR
#define CUSTOM_ALLOCATOR


#include <iostream>
#include <vector>

template <typename T>
class Allocator {
public:
    using value_type = T;
    using pointer = T*;
    using const_pointer = const T*;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;

    template <typename U>
    struct rebind {
        using other = Allocator<U>;
    };

    Allocator() noexcept {}

    template <typename U>
    Allocator(const Allocator<U>&) noexcept {}

    T* allocate(std::size_t n) {
        return static_cast<T*>(::operator new(n * sizeof(T)));
    }

    void deallocate(T* p, std::size_t n) {
        ::operator delete(p);
    }

    template <typename...Args>
    void construct(T* p, Args&& ...args) {
        ::new (p)T(std::forward<Args>(args)...);
    }
    void destroy(T* p, std::size_t n) {
        ::delete (p);
    }
};
#endif