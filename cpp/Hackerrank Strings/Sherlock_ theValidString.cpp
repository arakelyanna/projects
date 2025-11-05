string isValid(string s) {
    map<char, int>mp;
    map<int, int>mp2;

    for (int i = 0; i < s.length(); i++)
    {
        mp[s[i]]++;
    }
    for (int i = 0; i < mp.size(); i++)
    {
        mp2[mp['a' + i]]++;
    }
    for (auto it = mp.begin(); it != mp.end(); ++it)
        cout << it->first << " = " << it->second << '\n';
    cout << "\naaaaaaaaa\n";
    for (auto it = mp2.begin(); it != mp2.end(); ++it)
        cout << it->first << " = "  << it->second << '\n';

    if (mp2.size() == 1) return "YES";

    else if (mp2.size() == 2) {
        map<int, int>::iterator it1 = mp2.begin();
        map<int, int>::iterator it2 = mp2.end();
        if (abs(it1->first - it2->first) == 1 && mp2[max(it1->first, it2->first)] == 1)
            return "YES";
    }
    else return "NO";
}