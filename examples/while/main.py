batches = [4, -1, 3, 0, 9]
i = 0
total = 0

while i < len(batches):
    amount = batches[i]
    i += 1
    if amount == 0:
        break
    if amount == -1:
        continue
    total += amount

print(total)
