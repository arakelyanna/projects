#include <iostream>
#include "grep.hpp"

int main(int argc, char* argv[]){
    grep Grep(argc, argv);
    if (argc < 3)
    {
        return 1;
    }
    Grep.search();
    return 0;
}