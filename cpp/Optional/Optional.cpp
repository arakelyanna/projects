#include <iostream>
#include "Optional.h"

struct MyStruct {
    int a;
    MyStruct(int a, int b) : a(a) {}
};

int main()
{
    Optional<int> x, y;
    x = 97;
    std::cout << x.value() << '\n' << x.has_value() << '\n';
    y = std::move(x);
    x.reset();
    std::cout << *(x.operator->()) << '\n' << x.has_value() << '\n';

    try {
        std::cout << y.value() + 8<< std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }

    Optional<MyStruct> obj; obj.emplace(3, 7);
    std::cout << obj.has_value();
    obj.reset();
    std::cout << obj.has_value();

    return 0;
}
