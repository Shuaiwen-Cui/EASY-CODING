letters = "ABC"
chosen = []
results = []


def choose(start):
    if len(chosen) == 2:
        results.append("".join(chosen))
        return

    for i in range(start, len(letters)):
        chosen.append(letters[i])
        choose(i + 1)
        # 撤销本次选择，尝试同一位置的下一个字母。
        chosen.pop()


choose(0)
print(*results)
