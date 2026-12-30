n = int(input())
values = []
while len(values) < n:
    values.extend(map(int, input().split()))
print(*reversed(values))
