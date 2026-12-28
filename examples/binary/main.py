values = [1, 3, 3, 3, 8]
target = 3
left, right = 0, len(values)

while left < right:
    mid = (left + right) // 2
    if values[mid] < target:
        left = mid + 1
    else:
        # 即使命中，左侧也可能有更早的相同元素。
        right = mid

print(left)
