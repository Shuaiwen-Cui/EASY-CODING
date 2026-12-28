t = [-8, -3, -6, -3]
best = 0

for i in range(1, len(t)):
    if t[i] > t[best]:
        best = i

print(best + 1)
