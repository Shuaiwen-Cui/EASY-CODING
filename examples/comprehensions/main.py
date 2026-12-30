prices = [5, 12, 8, 15]
discounted = [p - 2 for p in prices if p >= 10]
squares = (p * p for p in discounted)

first = next(squares)
remaining = sum(squares)

print(discounted)
print(first, remaining)
