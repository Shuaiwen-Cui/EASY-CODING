from collections import deque  # 从队尾加入任务，从队头取出任务

tasks = deque()
for name in ["A", "B", "C"]:
    tasks.append(name)

order = []
while tasks:
    current = tasks.popleft()
    order.append(current)
    if current == "A":
        # 新任务排在已经等待的任务之后。
        tasks.append("D")

print(*order)
