edges = [(0, 1), (0, 2), (1, 3), (2, 3)]
neighbors = [[] for _ in range(5)]

# 无向边的两个端点互为邻居。
for a, b in edges:
    neighbors[a].append(b)
    neighbors[b].append(a)

degrees = [len(row) for row in neighbors]
print(*degrees)
