meetings = [(0, 6), (1, 3), (2, 5), (3, 4), (4, 7)]
meetings.sort(key=lambda meeting: meeting[1])

count = 0
last_end = None
for start, end in meetings:
    # 上一场结束时，下一场可以立刻开始。
    if last_end is None or start >= last_end:
        count += 1
        last_end = end

print(count)
