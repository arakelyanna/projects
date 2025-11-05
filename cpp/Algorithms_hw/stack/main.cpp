#include <iostream>
#include "Stack.h"

int main(){
    try{
        LinkedStack<int> st;
        st.push(1);
        st.push(-65);
        st.push(3);
        st.push(2);
        st.swap(0, 2);

        while (!st.empty())
        {
            std::cout << st.top() << ' ';
            st.pop();
        }
    }
    catch(std::exception& e){
        std::cout<< e.what();
    }
    return 0;
}