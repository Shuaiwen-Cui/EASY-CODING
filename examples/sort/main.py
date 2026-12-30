values = [5, 2, 4, 2]

for i in range(1, len(values)):
    key = values[i]
    j = i
    # 只移动严格更大的项，让相等的元素保留原来的先后顺序。
    while j > 0 and values[j - 1] > key:
        values[j] = values[j - 1]
        j -= 1
    values[j] = key

print(*values)
