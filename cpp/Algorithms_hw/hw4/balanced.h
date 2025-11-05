#pragma once
#include "../stack/Stack.h"
#include <iostream>
#include <stack>

bool isBalanced(const std::string& text){
    ArrayStack<20, char> st;
    for (char c : text) {
        switch (c) {
        case '(':
            st.push(c);
            break;
        case '{':
            st.push(c);
            break;
        case '[':
            st.push(c);
            break;
        case ')':
            if (!st.empty() && st.top() == '(')
            {
                st.pop();
            }else{
                return false;
            }
            break;
        case '}':
            if (!st.empty() && st.top() == '{')
            {
                st.pop();
            }else{
                return false;
            }
            break;
        case ']':
            if (!st.empty() && st.top() == '[')
            {
                st.pop();
            }else{
                return false;
            }
            break;
        default:
            std::cerr << c << " is not a type of parenthese\n";
            return false;
        }
    }
    return st.empty();
}

bool isPolidrome(const std::string& word){
    std::stack<char> st;
    for (size_t i = 0, j = word.size() - 1; i < word.size() / 2; i++, j--)
    {
        st.push(word[i]); //k
        if (i!=j && word[j] == st.top())
        {
            st.pop();
        }
        else
            return false;
        
    }
    return st.empty();    
}
