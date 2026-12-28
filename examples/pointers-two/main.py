values = [1, 2, 4, 7, 11]
target = 9
left, right = 0, len(values) - 1

# 两个下标不能指向同一个元素。
while left < right:
    total = values[left] + values[right]
    if total == target:
        print(left, right)
        break
    if total < target:
        left += 1
    else:
        right -= 1
else:
    print("none")
