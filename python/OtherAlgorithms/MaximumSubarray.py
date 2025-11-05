from math import inf

def MaximumSubarray_Crossing(l: list, low: int, mid: int, high: int):
    leftSum = -inf
    s = 0; maxLeft= maxRight=0
    for i in range(mid, low, -1):
       s+=l[i]
       if s > leftSum:
           leftSum=s
           maxLeft=i
    rightSum = -inf
    s=0
    for j in range(mid+1, high):
       s+= l[j]
       if s> rightSum:
           rightSum=s
           maxRight=j
    return [l[maxLeft:maxRight+1], leftSum + rightSum]

def MaximumSubarray(l: list, low: int, high: int):
    if high==low:
        return l[low:high+1], l[low]
    else:
        mid = (low + high)//2
        left, leftSum = MaximumSubarray(l, low, mid)
        right, rightSum = MaximumSubarray(l,mid+1, high)
        cross, crossSum = MaximumSubarray_Crossing(l, low, mid, high)
        if leftSum >= rightSum and leftSum > crossSum:
            return [left, leftSum]
        elif rightSum >= leftSum and rightSum >= crossSum:
            return right, rightSum
        else: return [cross, crossSum]



if __name__=='__main__':
    l = [ 13, 18, 20, -7, 12, -5, -3, -25, 20, -3, -16, -23, -22, 15, -4, 7]
    
    print('\n'+str(l))
    result = MaximumSubarray(l, 0, len(l)-1)
    print(result[0])
    print(result[1])