edges = [(0, 1), (0, 2), (1, 3), (2, 3)]
neighbors = [[] for _ in range(5)]
for a, b in edges:
    neighbors[a].append(b)
    neighbors[b].append(a)

visited = set()


def visit(node):
    visited.add(node)
    for other in neighbors[node]:
        if other not in visited:
            visit(other)


components = 0
for node in range(len(neighbors)):
    # 每遇到一个还没访问过的起点，就找到一个新分量。
    if node not in visited:
        components += 1
        visit(node)

print(components)
