def last_score(scores):
    if not scores:
        return "empty"
    index = len(scores) - 1
    return scores[index]


print(last_score([7, 9, 3]))
print(last_score([8]))
print(last_score([]))
