from math import inf

def MergeSort(a, p, r):
    """
    O(nlg(n))
    """
    def Merge(a, p, q, r):
        """
        O(n)
        """ # p <= q < r
        Lt=a[p:q] + [inf]      # [p:q]
        Rt=a[q:r] + [inf]      # [q:r]

        i=j=0
        for k in range(p, r):
            if Lt[i] <= Rt[j]:
                a[k]=Lt[i]
                i+=1
            else:
                a[k]=Rt[j]
                j+=1

    if r - p > 1:
        q=(p+r)//2
        MergeSort(a, p, q)
        MergeSort(a, q, r)
        Merge(a, p, q, r)

if __name__=='__main__':
    l = [9, 8, 1,10, -9, 1, 0]
    
    print('\n'+str(l))
    MergeSort(l, 0, len(l))
    print(l, '\n', )