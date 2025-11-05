#include <iostream>
#include <cstdlib>
using namespace std;
template <typename T>
class myvector
{
    size_t size;
    size_t capacity;
    T* p = nullptr;
public:
    myvector (std::initializer_list<T> values)
    {
        if (!p)
        {
            delete[]p;
            p = nullptr;
        }
        size = values.size();
        capacity = size;

        p = (T*)malloc(capacity*sizeof(T));
        if (!p) return;

        for (size_t i = 0; i < size; ++i) {
            p[i] = *(values.begin() + i);
        }
    }
    myvector(size_t size, T default_value) : size(size), capacity(size)
    {
        if (!p)
        {
            delete[]p;
            p = nullptr;
        }
        p = (T*)malloc(capacity*sizeof(T));
        if (!p) return;

        for (size_t i = 0; i < size; ++i) {
            p[i] = default_value;
        }
    }
    void push_back(T value)
    {
        if (capacity == 0) {
            capacity = 1;
            p = (T*)malloc(capacity * sizeof(T));
        }

        if (size >= capacity)
        {
            capacity *= 2;
            p = (T*)realloc(p, capacity * sizeof(T));
            if (!p) return;

        }
        p[size++] = value;
    }
    void insert(size_t index, T value)
    {
        if ((index < 0 || index > size) || !p) return;
        if (size >= capacity)
        {
            capacity *= 2;
            p = (T*)realloc(p, capacity * sizeof(T));
            if (!p) return;
        }
        T mid;
        for (size_t i = size; i > index; i--)
        {
            p[i] = p[i - 1];
        }
        p[index] = value;
        size++;
    }
    void pop_back()
    {
        if (size > 1) size--;
        else if (size == 1)
        {
            size=0;
            delete[]p;
            p = nullptr;
        }
        else
        {
            cout << "Empty";
            return;
        }
    }
    size_t getSize() {
        return size;
    }

    void clear()
    {
        size = 0;
    }

    T& operator[](size_t index) {
        return p[index];
    }

    ~myvector()
    {
        if (p)
        {
            free(p);
            p = nullptr;
        }
    }
};
int main() {
    myvector<char> arr = {'a', '|', 'o'};
    for (int i = 0; i < arr.getSize(); i++)
    {
        cout << arr[i] << ' ';
    }
    cout << endl;
    arr.insert(3, 'b');
    for (int i = 0; i < arr.getSize(); i++)
    {
        cout << arr[i] << ' ';
    }
    cout << endl;
    arr.pop_back();
    for (int i = 0; i < arr.getSize(); i++)
    {
        cout << arr[i] << ' ';
    }
    return 0;
}
