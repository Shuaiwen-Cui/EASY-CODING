from bisect import bisect_left
from heapq import nsmallest
from itertools import combinations
from math import ceil

weights = [2, 5, 8, 9]
pairs = combinations(weights, 2)
lightest = nsmallest(3, (a + b for a, b in pairs))
index = bisect_left(lightest, 10)
boxes = ceil(lightest[index] / 4)

print(*lightest)
print(index, boxes)
