def InsertionSort(a: list):
    """
    O(n^2)
    """
    for j in range(1, len(a)):
        key = a[j] # [-9, 1, 8, 9, 10, 10] key = 2
        i = j-1
        while i >= 0 and a[i] > key: # key-n drvox qartn a, isk a[i] arden mejy exox qartern en vori het hamematum a key-n
            a[i+1] = a[i] # berum a aj
            i = i-1
        a[i+1]=key # vory vor poqr er dra hajord texum dnum em



if __name__=='__main__':
    l = [9, 8, 1,10, -9, 1]
    
    print('\n'+str(l))
    InsertionSort(l)
    print(l, '\n', )