#include <iostream>
using namespace std;
void intval()
{
    for (int c; cin >> c; )
    {
        cout << c << " is " << static_cast<char>(c % 255);
    }
}
int main() {
    intval();
    return 0;
}
