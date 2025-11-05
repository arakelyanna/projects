#include "../stack/Stack.h"
#include "balanced.h"
#include "../stack/operationfix.h"

float calculator(const std::string& expr){
    float op = 0;
    std::stack<float> st;

    for (size_t i = 0; i < expr.size(); ++i){
        if (expr[i] == ' ') { continue;}
        else if (isdigit(expr[i]))
        {
            op = isdigit(expr[i+1]) ? (expr[i]-'0')*10 + (expr[i++ +1]-'0') : (expr[i]-'0');

            while (isdigit(expr[i+1]))
            {
                op = op*10 + (expr[i+1]-'0');
                i++;
            }
            st.push(op);
            
        }
        else if (isOperator(expr[i])){
            op = st.top(); st.pop();
            switch (expr[i])
            {
            case '+':
                op = op + st.top(); st.pop();
                break;
            case '-':
                op = st.top() - op ; st.pop();
                break;
            case '*':
            op = op * st.top(); st.pop();
            break;
            case '/':
                op =st.top() /  op; st.pop();
                break;
            case '^':
                op = std::pow(st.top(), op); st.pop();
                break;
            default:
                break;
            }
            st.push(op);
        }
        else
            throw std::runtime_error("unkown variable");
    }
    return(st.top());
}
