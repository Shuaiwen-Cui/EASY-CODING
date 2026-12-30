route = ["A", "B", "C", "D", "E"]
start, *stops, end = route
outbound = route[1:4]
inbound = stops[::-1]

print(start, end)
print(*outbound)
print(*inbound)
