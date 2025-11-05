def SelectionSort(a: list):
    """
    O(n^2)
    """
    for i in range(len(a)): 
        k = i 
        for j in range(i+1, len(a)):
            if a[j] < a[k]:
                k = j 
        a[k], a[i] = a[i], a[k] 


if __name__=='__main__':
    l = [64, 25, 12, 22, 11]
    
    print('\n'+str(l))
    SelectionSort(l)
    print(l, '\n', )