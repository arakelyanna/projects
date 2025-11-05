int alternatingCharacters(string s) {
    int ans = 0;
    
    for (int i = 0; i < s.length() - 1 ; i++)
    {
        if (s[i+1]==s[i]) ans++;
    } 
    
    return ans;
}