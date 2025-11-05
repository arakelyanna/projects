#include <iostream>
#include "calculator.h"

int main() {
    std::string line;
    std::getline(std::cin, line);
    std::string result =  postfix(line);
    std::cout<< calculator(result) << '\n';
    std::cout<< (result) << '\n';

    return 0;
}
