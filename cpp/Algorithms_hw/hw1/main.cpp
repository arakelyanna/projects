#include <iostream>
#include <math>

float power_n(float x, int n){
    std::cout << "O(n)'\n";
    if (n==0){
        return 1;
    }
    else if (n==1) return x;
    else  if (n >=0){
        return x*power_n(x, n-1);
    }
    else {
        return 1/power_n(x, -n);
    }
    
}

float power_logn(int x, int n){
    std::cout << "O(logn)\n";
    
    if (n==0) return 1;
    else if (n==1) return x;
    else {
        int half = round(n/2);
        float res = power_logn(x, half);
        if (n % 2 == 0) return res * res;
        else return res * res * x;
    }
}

int main(int argc, char** argv){
    // float x = std::stof(argv[1]);
    // int n = std::stof(argv[2]);
    int x; int n;
    std::cin >> x >> n;
    std::cout << power_logn(x, n) << '\n';

    return 0;
}
