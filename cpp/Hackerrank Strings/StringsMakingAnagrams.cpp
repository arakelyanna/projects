int makeAnagram(string a, string b) {
    int ans = 0, a_arr[26] = { 0 }, b_arr[26] = { 0 };
    
    for(int i = 0; i < a.size(); ++i)
        a_arr[a[i]-'a']++;
        
    for(int i = 0; i < b.size(); ++i)
        b_arr[b[i]-'a']++;
        
    for(int i = 0; i < 26; i++)
        ans += abs(a_arr[i]-b_arr[i]);
        
    return ans;
}