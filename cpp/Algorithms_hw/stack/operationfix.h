#include <iostream>
#include <string>
#include <stack>
#include <cmath>
#include "Stack.h"
#include "../hw4/balanced.h"

bool isOperand(char c)
{
  return std::isalpha(c) || std::isdigit(c);
}

bool isOperator(char c)
{
  switch (c)
  {
  case '+':
  case '-':
  case '/':
  case '*':
  case '^':
    return true;
  }
  return false;
}
int priority(char c) {
    switch (c) {
        case '+':
        case '-': return 1;
        case '*':
        case '/': return 2;
        case '^': return 3;
        default:  return -1;
    }
}

std::string postfix(std::string expr){
    std::string result;
    LinkedStack<char> st;
    for (const char c: expr){
        if(c=='('){
            if (!isBalanced(expr))
            {
                throw std::runtime_error("parenthesis are not balanced\n");
            }
            st.push(c);
        }
        else if (c==')'){
            while(!st.empty() && st.top()!='('){
                result.push_back(st.top());
                st.pop();
            }
            st.pop();
        }
        else if(isOperand(c)){
            result.push_back(c);
        }
        else if(isOperator(c)){
            result.push_back(' ');
            while(!st.empty() && ((priority(c) < priority(st.top())) || 
       (priority(c) == priority(st.top()) && c != '^')) && isOperator(st.top())){
                result.push_back(st.top());
                st.pop();
            }
            st.push(c);
        }
        else{
            throw std::runtime_error("unkown symbol");
        }
    }
    while (!st.empty())
    {
        result.push_back(st.top());
        st.pop();
    }
    return result;
}
