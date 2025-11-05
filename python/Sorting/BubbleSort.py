def BubbleSort(l: list):
    """
    O(n^2)
    """
    for i in range(len(l)):
        for j in range(len(l)):
            if l[j] > l[i]:
                l[j], l[i] = l[i], l[j]


if __name__=='__main__':
    l = [9, 8, 1,10, -9, 1]
    
    print('\n'+str(l))
    BubbleSort(l)
    print(l, '\n', )