def first_repeat(values):
    seen = set()
    for value in values:
        if value in seen:
            return value
        seen.add(value)
    return "none"


print(first_repeat([4, 7, 4, 2, 7]))
