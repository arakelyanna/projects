import MergeSort

def BinarySearch(a: list, n: float | int):
    half=len(a)//2
    if(len(a)<0): return -1
    elif(a[half]>n):
        return BinarySearch(a[:half], n)
    elif(a[half]>n):
        return BinarySearch(a[half:], n)
    elif a[half] == n:
        return half

if __name__=='__main__':
    l=[1, 3, 4, 5, 0, -7]
    MergeSort.MergeSort(l, 0, len(l))
    print(BinarySearch(l, 552))