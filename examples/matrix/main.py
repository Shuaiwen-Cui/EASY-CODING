seats = [
    [1, 0, 1],
    [0, 0, 1],
]

seats[1][0] = 1
free = 0
for row in seats:
    free += row.count(0)

print(free)
