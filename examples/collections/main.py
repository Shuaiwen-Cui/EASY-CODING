from collections import Counter, defaultdict, deque

tasks = deque([("A", 3), ("B", 2), ("A", 4)])
counts = Counter()
minutes = defaultdict(list)

while tasks:
    team, duration = tasks.popleft()
    counts[team] += 1
    minutes[team].append(duration)

for team in sorted(counts):
    print(team, counts[team], sum(minutes[team]))
