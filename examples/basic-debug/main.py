values = [-8, -3, -6]

if not values:
    print("no data")
else:
    # 故意从 0 开始，观察全负数时的错误结果。
    wrong = 0
    for value in values:
        if value > wrong:
            wrong = value

    # 正确版本先选第一项，再比较余下的项。
    best = values[0]
    for i in range(1, len(values)):
        if values[i] > best:
            best = values[i]

    print(wrong, best)
