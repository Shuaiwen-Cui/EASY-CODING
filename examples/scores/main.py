scores = [-1, 60, 90, 105, 75]
valid = [score for score in scores if 0 <= score <= 100]

if valid:
    passed = sum(1 for score in valid if score >= 60)
    mean = sum(valid) / len(valid)
    print(len(valid), passed, f"{mean:.1f}")
else:
    print("no data")
