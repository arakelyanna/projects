def CountingSort(a: list):
    k=max(a)+1
    c = [0 for _ in range(k)]
    b = [0 for _ in range(len(a))]

    for i in range(len(a)):
        c[a[i]] += 1

    for i in range(1, k):
        c[i] += c[i-1]

    for i in range(len(a)-1, -1, -1):
        b[c[a[i]] - 1] = a[i]
        c[a[i]] = c[a[i]]-1

    return b


if __name__=='__main__':
    a=[1, 4, 2, 0, 5, 3, 3, 0, 1]; 

    print(a, CountingSort(a))