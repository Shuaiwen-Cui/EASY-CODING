from heapq import heappop, heappush  # 弹出最小值或把新值压入小顶堆

heap = []
for value in [5, 2, 7, 1]:
    heappush(heap, value)

# 每次弹出后，堆顶都会重新变成剩余元素中的最小值。
first = heappop(heap)
second = heappop(heap)
print(first, second)
