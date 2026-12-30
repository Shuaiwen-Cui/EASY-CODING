names = ["Ada", "Bo", "Cy"]
scores = [82, 95, 71]

pairs = zip(scores, names)
ranking = sorted(pairs, reverse=True)
for rank, (score, name) in enumerate(ranking, start=1):
    print(rank, name, score)

total = sum(scores)
high = any(score >= 90 for score in scores)
passed = all(score >= 60 for score in scores)
print(total, high, passed)
