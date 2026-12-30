text = input()
pattern = input()
positions = []
pos = text.find(pattern)
while pos != -1:
    positions.append(pos)
    pos = text.find(pattern, pos + 1)

if positions:
    print(*positions)
else:
    print(-1)
