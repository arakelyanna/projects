#include <bitset>
#include <iostream>
#include <algorithm>
#include <fstream>
#include <string>

using namespace std;

int random_num(int n)
{
    return (rand() % n);
}


int writeIps(string path) {
    ofstream file(path);
    if (!file) return -89;

    for (int i = 0; i < 100; i++)
    {
        file << random_num(256) << '.' << random_num(256) << '.' << random_num(10) << '.' << random_num(10) << '\n';
    }

    file.close();
    return 0;
}

int detokenize(string path)
{

    ifstream file(path);
    if (!file) {
        cout << "error_" << path << endl;
        return -4;
    }
    ofstream ipsWithoutDots("ipsWithoutDots.txt");
    if (!ipsWithoutDots) {
        cout << "error_ipsWithoutDots.txt" << endl;
        return -4;
    }
    string w;
    while (file>>w)
    {
        w.erase(remove(w.begin(), w.end(), '.'), w.end());
        ipsWithoutDots << w << '\n';
    }
    file.close();
    ipsWithoutDots.close();

    return 0;
}
int answer(string path)
{
    int duplicateCount = 0;
    ifstream file(path);
    if (!file) {
        cout << "error_" << path << endl;
        return -4;
    }
    auto isSame = std::make_unique<bitset<100000000>>();
    int arr[100]{0};
    string w; int i = 0, j, wInt=0;
    for (i=0, j = 0; file >> w; j++, ++i) 
    {
        wInt = stoi(w);
        arr[i] = wInt;
        
    }
    for (size_t i = 0; i < 100; i++)
    {
        if (!(*isSame)[arr[i]]) {
            (*isSame)[arr[i]].flip();
        }
        else {
            duplicateCount++;
        }

    }
    file.close();
    return duplicateCount;
}
int main()
{
    
    string path = "ips.txt";
    //detokenize(path);
    //writeIps(path);
    std::cout << answer("ipsWithoutDots.txt") << std::endl;
    return 0;
}
