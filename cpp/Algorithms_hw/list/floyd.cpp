#include "List.h"


// bool containsCycle(const List<int>& lst){
//     if (lst.empty()) return false;

//     auto fast = lst.getHead();
//     auto slow = lst.getHead();

//     while (fast->next && fast->next->next)
//     {
//         fast = fast->next->next;
//         slow = slow->next;
//         if(fast == slow) return true;
//     }
//     return false;
// }
void print(const List<int>& l){
    for (size_t i = 0; i < l.size(); i++)
    {
        std::cout << l.operator[](i)<<' ';
    }
    std::cout << '\n';
} 

int main(){
    try
    {
        CyclicList<int> l;
        l.push_back(3);
        l.push_back(2);
        print(l);
        l.pop_back();
        print(l);
        l.push_front(0);
        print(l);
        l.push_front(-1);
        print(l);
        l.insert(100, 1);
        print(l);
        // l.pop_front();
        print(l);
        l.erase(2);
        print(l);

    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    return 0;
}