#include <iostream>
#include <functional>

template <typename T>
T hah(T a, T b, T c) {
    return a + b * c;
}

int main() {
    std::function<int(int, int)> add = std::bind(hah<int>, 6,std::placeholders::_2,  std::placeholders::_1);
    std::cout << add(4, 2) << std::endl;
    return 0;
}
