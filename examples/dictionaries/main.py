visits = ["A", "B", "A", "C", "B"]
counts = {}
seen = set()

for room in visits:
    counts[room] = counts.get(room, 0) + 1
    seen.add(room)

required = {"A", "B", "C", "D"}
missing = required - seen
print(counts["A"], len(seen))
print(*sorted(missing))
