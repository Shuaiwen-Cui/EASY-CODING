from collections import deque  # 让先发现的站点先出队，按距离逐层搜索

edges = [(0, 1), (0, 2), (1, 3), (2, 3)]
neighbors = [[] for _ in range(5)]
for a, b in edges:
    neighbors[a].append(b)
    neighbors[b].append(a)

distance = [-1] * len(neighbors)
distance[0] = 0
queue = deque([0])

while queue:
    current = queue.popleft()
    for other in neighbors[current]:
        if distance[other] == -1:
            # 第一次到达时就记下距离，避免重复入队。
            distance[other] = distance[current] + 1
            queue.append(other)

print(*distance)
