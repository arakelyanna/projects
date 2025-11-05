#include "Queue.h"

template<typename T>
void Queue<T>::push(const T& value){
    if (!empty())
    {
        queue.push_back(value);
    }
    else
        throw 
}