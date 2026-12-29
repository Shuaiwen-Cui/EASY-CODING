from bisect import bisect_left  # 定位第一个达到重量门槛的下标
from heapq import nsmallest  # 选出总重最小的三组
from itertools import combinations  # 列出任选两袋谷物的组合
from math import ceil  # 向上取整，算出所需箱数

weights = [2, 5, 8, 9]
pairs = combinations(weights, 2)
lightest = nsmallest(3, (a + b for a, b in pairs))
index = bisect_left(lightest, 10)
boxes = ceil(lightest[index] / 4)

print(*lightest)
print(index, boxes)
