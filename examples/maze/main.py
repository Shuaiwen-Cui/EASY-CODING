from collections import deque  # 让待搜索的格子按入队顺序逐层展开


def shortest_path(grid):
    if not grid or not grid[0]:
        return -1
    height = len(grid)
    width = len(grid[0])
    distance = [[-1] * width for _ in range(height)]
    queue = deque()

    for row in range(height):
        for col in range(width):
            if grid[row][col] == "S":
                distance[row][col] = 0
                queue.append((row, col))

    directions = [(-1, 0), (1, 0), (0, -1), (0, 1)]
    while queue:
        row, col = queue.popleft()
        if grid[row][col] == "E":
            return distance[row][col]

        for dr, dc in directions:
            r, c = row + dr, col + dc
            # 先检查边界，再判断是否为墙或已经走过的格子。
            if not (0 <= r < height and 0 <= c < width):
                continue
            if grid[r][c] == "#" or distance[r][c] != -1:
                continue
            distance[r][c] = distance[row][col] + 1
            queue.append((r, c))

    return -1


maze = ["S..#", ".#..", "...E"]
print(shortest_path(maze))
