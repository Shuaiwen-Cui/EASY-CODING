values = [3, 1, 4, 2]
prefix = [0]
for value in values:
    prefix.append(prefix[-1] + value)

# prefix[k] 表示前 k 项之和。
first = prefix[4] - prefix[1]
second = prefix[2] - prefix[0]
print(first, second)
