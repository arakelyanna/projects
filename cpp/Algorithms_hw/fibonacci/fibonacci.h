#pragma once
#include <iostream>
#include <vector>
#include <math.h>

const double PHI = 1.618033988749895;


template <typename T, typename = std::enable_if_t<std::is_arithmetic<T>::value>>
T power_logn(const T x, const int n){
    if (n==0) return 1;
    else if (n==1) return x;
    else {
        int half = n/2;
        T res = power_logn(x, half);
        if (n % 2 == 0) return res * res;
        else return res * res * x;
    }
}
namespace fibonacci_with_matrix{
    struct Matrix {
        long long m[2][2]={0};
        long long* operator[](int i){
            return m[i];
        }
        void show(){
            std::cout << m[0][0] << ' ' << m[0][1] << '\n';
            std::cout << m[1][0] << ' ' << m[1][1] << '\n';
        }
    };

    Matrix multiply_matrixes(Matrix matrix1, Matrix matrix2){
        Matrix result;
        result[0][0] = matrix1[0][0]*matrix2[0][0] + matrix1[0][1]*matrix2[1][0];
        result[0][1] = matrix1[0][0]*matrix2[0][1] + matrix1[0][1]*matrix2[1][1];
        result[1][0] = matrix1[1][0]*matrix2[0][0] + matrix1[1][1]*matrix2[1][0];
        result[1][1] = matrix1[1][0]*matrix2[0][1] + matrix1[1][1]*matrix2[1][1];
        return result;
    }

    Matrix power_logn(const Matrix matrix, const int n){
        if (n==0){
            Matrix identity;
            identity[0][0] = 1;
            identity[1][1] = 1;
            return identity;
        }
        else if (n==1) return matrix;
        else {
            int half = n/2;
            Matrix res = power_logn(matrix, half);
            if (n % 2 == 0) return multiply_matrixes(res, res);
            else return multiply_matrixes(multiply_matrixes(res, res), matrix);
        }
    }

    int the_best_fibonacci(const int n){
        Matrix x;
        x[0][0]=x[0][1]=x[1][0]=1;
        Matrix result=power_logn(x, n);
        return result[0][1];
    }
}

int iterative_fibonacci(const int n){
    if (n==0) return 1;

    int seq[n] = {0};
    seq[0] = 1; seq[1] = 1;
    for (int i = 2; i < n; i++)
    {
        seq[i] = seq[i-1] + seq[i-2];
    }
    return seq[n-1];
}


int recursive_fibonacci(const int n){
    if (n==0) return 0;
    else if (n==1) return 1;
    else 
        return recursive_fibonacci(n-1) + recursive_fibonacci(n-2);
}


int fibonacci_with_fi(const int n){
    return power_logn(PHI, n);    
}


int fibonacci_with_vec(const int n){
    if (n == 0) return 0;
    if (n == 1) return 1;
    static std::vector<int> calculated_values={0, 1};
    if (n < calculated_values.size()) return calculated_values[n];
    else {
        calculated_values.push_back(fibonacci_with_vec(n-1) + fibonacci_with_vec(n-2));
        return calculated_values[n];
    }
}