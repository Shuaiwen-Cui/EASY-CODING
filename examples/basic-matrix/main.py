readings = [
    [2, 4, 6],
    [3, 5, 7],
]

# 固定第二列，依次读取每台设备的测量值。
column = 1
total = 0
for row in readings:
    if column < 0 or column >= len(row):
        print("invalid")
        break
    total += row[column]
else:
    # 每一行都有这一列，循环正常结束后才打印总和。
    print(total)
