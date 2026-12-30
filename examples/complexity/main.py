values = [2, 4, 6, 8, 10, 12, 14, 16]
target = 16

# 已知目标在末项时，可以直接访问。
last_reads = 0
if values:
    last = values[-1]
    last_reads += 1

linear_reads = 0
for value in values:
    linear_reads += 1
    if value == target:
        break

# 区间包含 left，不包含 right。每轮只读取一次中间元素。
binary_reads = 0
left, right = 0, len(values)
while left < right:
    mid = (left + right) // 2
    value = values[mid]
    binary_reads += 1
    if value == target:
        break
    if value < target:
        left = mid + 1
    else:
        right = mid

print(last_reads, linear_reads, binary_reads)
