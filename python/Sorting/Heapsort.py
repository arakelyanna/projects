import math


def left(i: int):
    return i + (2**i)

def right(i: int):
    return i + (2**i + 1)

def MaxHeapify(a: list, i: int, heapsize: int):#O(logn)
    l = left(i)
    r = right(i)
    if l <= heapsize and a[l] > a[i]:
        largest = l
    else: largest = r
    if r <= heapsize and a[r] > a[i]:
        largest = r
    if largest != i:
        a[i], a[largest] = a[largest], a[i]
        MaxHeapify(a, largest, heapsize)

def BuildMaxHeap(a: list, heapsize: int):
    heapsize = len(a)
    for i in range(len(a) // 2, 0, -1):
        MaxHeapify(a, i, heapsize)

def HeapSort(a: list):
    heapsize = len(a)
    BuildMaxHeap(a, heapsize)
    for i in range(len(a), 1, -1):
        a[0], a[i] = a[i], a[0]
        heapsize = heapsize - 1
        MaxHeapify(a, 0, heapsize)




if __name__=='__main__':
    l = [9, 8, 1,10, -9, 1]

    HeapSort(l)

    print(l)