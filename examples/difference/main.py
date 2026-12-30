n = 5
changes = [0] * (n + 1)

for left, right, delta in [(1, 4, 2), (2, 5, 1)]:
    # 从 left 开始生效，到 right 恢复原状。
    changes[left] += delta
    changes[right] -= delta

values = []
current = 0
for i in range(n):
    current += changes[i]
    values.append(current)

print(*values)
