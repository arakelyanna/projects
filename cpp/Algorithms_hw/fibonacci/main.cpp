#include <iostream>
#include "fibonacci.h"

int main(int argc, char** argv){
    int n = std::stoi(argv[1]);

    std::cout << "Iterative Fibonacci Algorithm: "<< iterative_fibonacci(n) << '\n';
    std::cout << "Recursive Fibonacci Algorithm: "<< recursive_fibonacci(n) << '\n';
    std::cout << "Fibonacci Algorithm with fi: "<< fibonacci_with_fi(n) << '\n';
    std::cout << "Fibonacci Algorithm with vector: "<< fibonacci_with_vec(n) << '\n';
    std::cout << "Fibonacci Algorithm with a matrix: "<< fibonacci_with_matrix::the_best_fibonacci(n) << '\n';
    return 0;
}