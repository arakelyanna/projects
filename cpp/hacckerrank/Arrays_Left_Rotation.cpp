vector<int> rotLeft(vector<int> a, int d) {
    int mid = 0;
    vector<int> b(a);

    for (int i = 0; i < b.size(); i++) {
        b[i] = a[(i + d)%b.size()];
    }

    return b;
}
